#include "app.h"

bool cmd_stats(const State *state, char *args[], int argc, const char **err) {
    (void)args;
    *err = NULL;
    if (argc != 0) {
        *err = "E_ARGS";
        return false;
    }
    if (!state_has_canvas(state)) {
        *err = "E_NO_CANVAS";
        return false;
    }
    int count = state->place_count;
    long total = 0;
    long matte = 0;
    int top = 0;
    int low = 0;
    bool first = true;
    int i;
    for (i = 0; i < state->place_count; i++) {
        const Placement *place = &state->places[i];
        int area = area_of(place);
        total += (long)area;
        matte += (long)matte_of(place, border_of(state, place->fid));
        if (first) {
            top = area;
            low = area;
            first = false;
        } else if (area > top) {
            top = area;
        } else if (area < low) {
            low = area;
        }
    }
    long canvas = state_area(state);
    long free_area = canvas - total;
    if (free_area < 0) {
        free_area = 0;
    }
    long mean = count > 0 ? total / count : 0;
    printf("STATS %d %d %d %ld %ld %ld %ld %d %d %ld\n", count,
           state->image_count, state->frame_count, canvas, total, free_area,
           mean, top, low, matte);
    return true;
}
