#include "app.h"

void state_init(State *state) {
    state->canvas_w = 0;
    state->canvas_h = 0;
    state->image_count = 0;
    state->frame_count = 0;
    state->place_count = 0;
}

bool state_has_canvas(const State *state) {
    return state->canvas_w > 0 && state->canvas_h > 0;
}

long state_area(const State *state) {
    return (long)state->canvas_w * (long)state->canvas_h;
}

void state_clone(State *dest, const State *src) {
    memcpy(dest, src, sizeof(State));
}

void state_restore(State *state, const State *snap) {
    memcpy(state, snap, sizeof(State));
}

int find_image(const State *state, int iid) {
    int i;
    for (i = 0; i < state->image_count; i++) {
        if (state->image_ids[i] == iid) {
            return i;
        }
    }
    return -1;
}

int find_frame(const State *state, int fid) {
    int i;
    for (i = 0; i < state->frame_count; i++) {
        if (state->frame_ids[i] == fid) {
            return i;
        }
    }
    return -1;
}

int find_place(const State *state, int pid) {
    int i;
    for (i = 0; i < state->place_count; i++) {
        if (state->place_ids[i] == pid) {
            return i;
        }
    }
    return -1;
}

int area_of(const Placement *place) {
    return place->w * place->h;
}

int matte_of(const Placement *place, int border) {
    int inner_w = place->w - 2 * border;
    int inner_h = place->h - 2 * border;
    if (inner_w < 0) {
        inner_w = 0;
    }
    if (inner_h < 0) {
        inner_h = 0;
    }
    return place->w * place->h - inner_w * inner_h;
}

int border_of(const State *state, int fid) {
    int index = find_frame(state, fid);
    if (index < 0) {
        return 0;
    }
    return state->frames[index].border;
}
