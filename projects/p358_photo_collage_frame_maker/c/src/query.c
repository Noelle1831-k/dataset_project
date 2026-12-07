#include "app.h"

static int compare_places(const void *left, const void *right) {
    const Placement *a = (const Placement *)left;
    const Placement *b = (const Placement *)right;
    if (a->y != b->y) {
        return a->y < b->y ? -1 : 1;
    }
    if (a->x != b->x) {
        return a->x < b->x ? -1 : 1;
    }
    if (a->pid != b->pid) {
        return a->pid < b->pid ? -1 : 1;
    }
    return 0;
}

bool cmd_list(const State *state, char *args[], int argc, const char **err) {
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
    Placement ordered[MAX_PLACEMENTS];
    int i;
    for (i = 0; i < state->place_count; i++) {
        ordered[i] = state->places[i];
    }
    qsort(ordered, (size_t)state->place_count, sizeof(Placement), compare_places);
    printf("LIST %d\n", state->place_count);
    i = 0;
    while (i < state->place_count) {
        int area = area_of(&ordered[i]);
        int matte = matte_of(&ordered[i], border_of(state, ordered[i].fid));
        printf("P %d %d %d %d %d %d %d %d %d\n",
               ordered[i].pid, ordered[i].iid, ordered[i].fid,
               ordered[i].x, ordered[i].y, ordered[i].w, ordered[i].h,
               area, matte);
        i++;
    }
    return true;
}
