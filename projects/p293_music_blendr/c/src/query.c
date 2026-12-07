#include "app.h"

static const int LIST_LO_MIN = 0;
static const int LIST_HI_MAX = 1000;

int parse_range(char **args, int nargs, int *lo, int *hi, char *err) {
    if (nargs != 2) {
        snprintf(err, 32, "%s", "ERR SYNTAX");
        return 0;
    }
    if (!parse_int(args[0], lo)) {
        snprintf(err, 32, "%s", "ERR RANGE");
        return 0;
    }
    if (!parse_int(args[1], hi)) {
        snprintf(err, 32, "%s", "ERR RANGE");
        return 0;
    }
    if (!in_range(*lo, LIST_LO_MIN, LIST_HI_MAX)) {
        snprintf(err, 32, "%s", "ERR RANGE");
        return 0;
    }
    if (!in_range(*hi, LIST_LO_MIN, LIST_HI_MAX)) {
        snprintf(err, 32, "%s", "ERR RANGE");
        return 0;
    }
    if (*lo > *hi) {
        snprintf(err, 32, "%s", "ERR RANGE");
        return 0;
    }
    return 1;
}

int scan_range(const Store *store, int lo, int hi, Track *out, int max_out) {
    int indices[STORE_CAP];
    int count = store_sorted_ids(store, indices);
    int used = 0;
    int i = 0;
    while (i < count && used < max_out) {
        const Track *track = &store->items[indices[i]];
        if (track->bpm >= lo && track->bpm <= hi) {
            out[used] = *track;
            used += 1;
        }
        i += 1;
    }
    return used;
}

void render_list(const Track *tracks, int count) {
    printf("LIST %d\n", count);
    int i = 0;
    while (i < count) {
        printf("%s %d %d %d %d\n", tracks[i].id, tracks[i].bpm, tracks[i].pitch,
               tracks[i].gain, tracks[i].dur);
        i += 1;
    }
}
