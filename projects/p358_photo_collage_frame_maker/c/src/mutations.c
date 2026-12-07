#include "app.h"

static bool fits(const State *state, int x, int y, int w, int h) {
    if (x < 0 || y < 0) {
        return false;
    }
    if (w < 1 || h < 1) {
        return false;
    }
    if (x + w > state->canvas_w) {
        return false;
    }
    if (y + h > state->canvas_h) {
        return false;
    }
    return true;
}

bool cmd_canvas(State *state, History *hist, char *args[], int argc,
                const char **err) {
    int vals[2];
    *err = NULL;
    if (!int_args(args, argc, 2, vals)) {
        *err = "E_ARGS";
        return false;
    }
    int w = vals[0];
    int h = vals[1];
    if (w < 1 || w > 4096 || h < 1 || h > 4096) {
        *err = "E_RANGE";
        return false;
    }
    history_push(hist, state);
    state->canvas_w = w;
    state->canvas_h = h;
    state->place_count = 0;
    return false;
}

bool cmd_image(State *state, History *hist, char *args[], int argc,
               const char **err) {
    int vals[3];
    *err = NULL;
    if (!int_args(args, argc, 3, vals)) {
        *err = "E_ARGS";
        return false;
    }
    int iid = vals[0];
    int w = vals[1];
    int h = vals[2];
    if (iid < 1 || iid > MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
        *err = "E_RANGE";
        return false;
    }
    if (find_image(state, iid) >= 0) {
        *err = "E_DUP";
        return false;
    }
    if (state->image_count >= MAX_IMAGES) {
        *err = "E_LIMIT";
        return false;
    }
    history_push(hist, state);
    int index = state->image_count;
    state->image_ids[index] = iid;
    state->images[index].w = w;
    state->images[index].h = h;
    state->image_count++;
    return false;
}

bool cmd_frame(State *state, History *hist, char *args[], int argc,
               const char **err) {
    int vals[2];
    *err = NULL;
    if (!int_args(args, argc, 2, vals)) {
        *err = "E_ARGS";
        return false;
    }
    int fid = vals[0];
    int border = vals[1];
    if (fid < 1 || fid > MAX_ID || border < 0 || border > 64) {
        *err = "E_RANGE";
        return false;
    }
    if (find_frame(state, fid) >= 0) {
        *err = "E_DUP";
        return false;
    }
    if (state->frame_count >= MAX_FRAMES) {
        *err = "E_LIMIT";
        return false;
    }
    history_push(hist, state);
    int index = state->frame_count;
    state->frame_ids[index] = fid;
    state->frames[index].border = border;
    state->frame_count++;
    return false;
}

bool cmd_place(State *state, History *hist, char *args[], int argc,
               const char **err) {
    int vals[7];
    *err = NULL;
    if (!int_args(args, argc, 7, vals)) {
        *err = "E_ARGS";
        return false;
    }
    int pid = vals[0];
    int iid = vals[1];
    int fid = vals[2];
    int x = vals[3];
    int y = vals[4];
    int w = vals[5];
    int h = vals[6];
    if (pid < 1 || pid > MAX_ID || iid < 1 || iid > MAX_ID) {
        *err = "E_RANGE";
        return false;
    }
    if (fid < 1 || fid > MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
        *err = "E_RANGE";
        return false;
    }
    if (!state_has_canvas(state)) {
        *err = "E_NO_CANVAS";
        return false;
    }
    if (find_image(state, iid) < 0) {
        *err = "E_NO_IMAGE";
        return false;
    }
    if (find_frame(state, fid) < 0) {
        *err = "E_NO_FRAME";
        return false;
    }
    if (find_place(state, pid) >= 0) {
        *err = "E_DUP";
        return false;
    }
    if (state->place_count >= MAX_PLACEMENTS) {
        *err = "E_LIMIT";
        return false;
    }
    if (!fits(state, x, y, w, h)) {
        *err = "E_RANGE";
        return false;
    }
    history_push(hist, state);
    int index = state->place_count;
    state->place_ids[index] = pid;
    state->places[index].pid = pid;
    state->places[index].iid = iid;
    state->places[index].fid = fid;
    state->places[index].x = x;
    state->places[index].y = y;
    state->places[index].w = w;
    state->places[index].h = h;
    state->place_count++;
    return false;
}

bool cmd_geom(State *state, History *hist, char *args[], int argc,
              const char **err) {
    int vals[5];
    *err = NULL;
    if (!int_args(args, argc, 5, vals)) {
        *err = "E_ARGS";
        return false;
    }
    int pid = vals[0];
    int x = vals[1];
    int y = vals[2];
    int w = vals[3];
    int h = vals[4];
    if (pid < 1 || pid > MAX_ID || w < 1 || w > 2048 || h < 1 || h > 2048) {
        *err = "E_RANGE";
        return false;
    }
    if (!state_has_canvas(state)) {
        *err = "E_NO_CANVAS";
        return false;
    }
    int index = find_place(state, pid);
    if (index < 0) {
        *err = "E_NO_PLACEMENT";
        return false;
    }
    if (!fits(state, x, y, w, h)) {
        *err = "E_RANGE";
        return false;
    }
    history_push(hist, state);
    state->places[index].x = x;
    state->places[index].y = y;
    state->places[index].w = w;
    state->places[index].h = h;
    return false;
}

bool cmd_drop(State *state, History *hist, char *args[], int argc,
              const char **err) {
    int vals[1];
    *err = NULL;
    if (!int_args(args, argc, 1, vals)) {
        *err = "E_ARGS";
        return false;
    }
    int pid = vals[0];
    if (pid < 1 || pid > MAX_ID) {
        *err = "E_RANGE";
        return false;
    }
    int index = find_place(state, pid);
    if (index < 0) {
        *err = "E_NO_PLACEMENT";
        return false;
    }
    history_push(hist, state);
    int last = state->place_count - 1;
    state->places[index] = state->places[last];
    state->place_ids[index] = state->place_ids[last];
    state->place_count--;
    return false;
}

bool cmd_undo(State *state, History *hist, char *args[], int argc,
              const char **err) {
    State snap;
    (void)args;
    *err = NULL;
    if (argc != 0) {
        *err = "E_ARGS";
        return false;
    }
    if (!history_last(hist, &snap)) {
        *err = "E_NO_UNDO";
        return false;
    }
    history_pop(hist);
    state_restore(state, &snap);
    return false;
}
