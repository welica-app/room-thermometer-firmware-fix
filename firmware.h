#ifndef FIRMWARE_H
#define FIRMWARE_H

#include <stdbool.h>

enum { SAMPLE_WINDOW_MS = 8 };

typedef struct {
    bool pending;
    int request_id;
    int request_ms;
    bool have_value;
    int tenths_c;
    bool stale;
} Firmware;

void init(Firmware *state);
void tick(Firmware *state, int now_ms);
void request(Firmware *state, int id, int now_ms);
void completion(Firmware *state, int id, int now_ms, int tenths_c);

#endif
