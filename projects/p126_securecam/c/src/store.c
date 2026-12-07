#include "app.h"

const char *cam_state(const Camera *cam) {
    if (cam->alerts > 0) {
        return "ALERT";
    }
    if (cam->warns > 0) {
        return "WARN";
    }
    return "OK";
}

long long camera_footprint(const Camera *cam) {
    long long bits = (long long)cam->bitrate * 86400;
    bits *= cam->retention;
    return bits / 8;
}

Camera *state_find(State *state, const char *cid) {
    for (int i = 0; i < state->cam_count; i += 1) {
        if (strcmp(state->cams[i].cid, cid) == 0) {
            return &state->cams[i];
        }
    }
    return NULL;
}

int state_count(const State *state) {
    return state->cam_count;
}

int state_add(State *state, const Camera *cam) {
    if (state->cam_count >= MAX_CAMS) {
        return 0;
    }
    state->cams[state->cam_count] = *cam;
    state->cam_count += 1;
    return 1;
}

int state_drop(State *state, const char *cid) {
    for (int i = 0; i < state->cam_count; i += 1) {
        if (strcmp(state->cams[i].cid, cid) != 0) {
            continue;
        }
        for (int j = i; j < state->cam_count - 1; j += 1) {
            state->cams[j] = state->cams[j + 1];
        }
        state->cam_count -= 1;
        return 1;
    }
    return 0;
}

int state_append_event(State *state, Camera *cam, int severity) {
    if (state->event_count >= MAX_EVENTS) {
        return 0;
    }
    state->events[state->event_count] = severity;
    state->event_count += 1;
    cam->sev_sum += severity;
    if (severity >= 7) {
        cam->alerts += 1;
    } else {
        cam->warns += 1;
    }
    return 1;
}

void state_snapshot(const State *state, Snapshot *snap) {
    snap->cam_count = state->cam_count;
    for (int i = 0; i < state->cam_count; i += 1) {
        snap->cams[i] = state->cams[i];
    }
    snap->event_count = state->event_count;
    for (int i = 0; i < state->event_count; i += 1) {
        snap->events[i] = state->events[i];
    }
}

void state_restore(State *state, const Snapshot *snap) {
    state->cam_count = snap->cam_count;
    for (int i = 0; i < snap->cam_count; i += 1) {
        state->cams[i] = snap->cams[i];
    }
    state->event_count = snap->event_count;
    for (int i = 0; i < snap->event_count; i += 1) {
        state->events[i] = snap->events[i];
    }
}

void result_add(Result *out, const char *format, ...) {
    if (out->count >= RESULT_LINES) {
        return;
    }
    char *target = out->lines[out->count];
    va_list args;
    va_start(args, format);
    vsnprintf(target, RESULT_WIDTH, format, args);
    va_end(args);
    out->count += 1;
}
