#include "firmware.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char header[] =
    "case,event_ms,event,request_id,temp_tenths,expect_state,expect_temp_tenths";

static bool split_row(char *row, char *fields[7])
{
    fields[0] = row;
    for (size_t index = 1; index < 7; ++index) {
        char *comma = strchr(fields[index - 1], ',');
        if (comma == NULL) {
            return false;
        }
        *comma = '\0';
        fields[index] = comma + 1;
    }
    return strchr(fields[6], ',') == NULL;
}

static bool parse_int(const char *input, int *output)
{
    char *end;
    errno = 0;
    long value = strtol(input, &end, 10);
    if (input == end || *end != '\0' || errno == ERANGE ||
        value < INT_MIN || value > INT_MAX) {
        return false;
    }
    *output = (int)value;
    return true;
}

static int invalid(FILE *input, const char *path, unsigned line)
{
    fprintf(stderr, "%s line %u invalid fixture\n", path, line);
    fclose(input);
    return 2;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage thermometer fixture.csv\n");
        return 2;
    }
    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        perror(argv[1]);
        return 2;
    }

    char row[512];
    if (fgets(row, sizeof row, input) == NULL) {
        return invalid(input, argv[1], 1);
    }
    row[strcspn(row, "\r\n")] = '\0';
    if (strcmp(row, header) != 0) {
        return invalid(input, argv[1], 1);
    }

    Firmware state;
    init(&state);
    char case_name[sizeof row] = "";
    int last_ms = 0;
    unsigned line = 1;
    unsigned checks = 0;
    bool all_pass = true;

    while (fgets(row, sizeof row, input) != NULL) {
        ++line;
        if (strlen(row) == sizeof row - 1 && strchr(row, '\n') == NULL) {
            return invalid(input, argv[1], line);
        }
        row[strcspn(row, "\r\n")] = '\0';
        char *fields[7];
        int now_ms;
        if (!split_row(row, fields) || fields[0][0] == '\0' ||
            !parse_int(fields[1], &now_ms) || now_ms < last_ms) {
            return invalid(input, argv[1], line);
        }
        if (case_name[0] == '\0') {
            strcpy(case_name, fields[0]);
        } else if (strcmp(case_name, fields[0]) != 0) {
            return invalid(input, argv[1], line);
        }
        last_ms = now_ms;
        tick(&state, now_ms);

        if (strcmp(fields[2], "CHECK") == 0) {
            bool expect_stale = strcmp(fields[5], "stale") == 0;
            bool expect_value = fields[6][0] != '\0';
            int expected = 0;
            if (fields[3][0] != '\0' || fields[4][0] != '\0' ||
                (!expect_stale && strcmp(fields[5], "fresh") != 0) ||
                (expect_value && !parse_int(fields[6], &expected))) {
                return invalid(input, argv[1], line);
            }
            char observed_temp[32] = "unavailable";
            if (state.have_value) {
                snprintf(observed_temp, sizeof observed_temp, "%d", state.tenths_c);
            }
            bool pass = state.stale == expect_stale &&
                        state.have_value == expect_value &&
                        (!expect_value || state.tenths_c == expected);
            printf("%s %d ms expected %s %s observed %s %s %s\n",
                   case_name, now_ms, fields[5],
                   expect_value ? fields[6] : "unavailable",
                   state.stale ? "stale" : "fresh", observed_temp,
                   pass ? "PASS" : "FAIL");
            ++checks;
            all_pass = all_pass && pass;
            continue;
        }

        int id;
        if (!parse_int(fields[3], &id) || id <= 0 ||
            fields[5][0] != '\0' || fields[6][0] != '\0') {
            return invalid(input, argv[1], line);
        }
        if (strcmp(fields[2], "REQUEST") == 0 && fields[4][0] == '\0') {
            request(&state, id, now_ms);
        } else if (strcmp(fields[2], "SAMPLE") == 0) {
            int tenths_c;
            if (!parse_int(fields[4], &tenths_c)) {
                return invalid(input, argv[1], line);
            }
            completion(&state, id, now_ms, tenths_c);
        } else {
            return invalid(input, argv[1], line);
        }
    }

    if (ferror(input) || checks == 0) {
        return invalid(input, argv[1], line);
    }
    fclose(input);
    return all_pass ? 0 : 1;
}
