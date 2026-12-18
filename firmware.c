#include "firmware.h"

void init(Firmware *state)
{
    *state = (Firmware){.stale = true};
}

void tick(Firmware *state, int now_ms)
{
    if (state->pending && now_ms - state->request_ms > SAMPLE_WINDOW_MS) {
        state->stale = true;
    }
}

void request(Firmware *state, int id, int now_ms)
{
    if (state->pending) {
        return;
    }
    state->pending = true;
    state->request_id = id;
    state->request_ms = now_ms;
}

void completion(Firmware *state, int id, int now_ms, int tenths_c)
{
    if (!state->pending || id != state->request_id ||
        now_ms - state->request_ms > SAMPLE_WINDOW_MS) {
        return;
    }
    state->pending = false;
    state->have_value = true;
    state->tenths_c = tenths_c;
    state->stale = false;
}
