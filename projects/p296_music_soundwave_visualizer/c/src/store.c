#include "app.h"

static void copy_text(char *destination, const char *source, int capacity) {
    int index = 0;
    while (index < capacity - 1 && source[index] != '\0') {
        destination[index] = source[index];
        index += 1;
    }
    destination[index] = '\0';
}

void store_init(Store *store) {
    store->count = 0;
}

void make_track(Track *track, const char *id, const char *title, int rate,
                const char *style) {
    copy_text(track->id, id, ID_LEN);
    copy_text(track->title, title, TITLE_LEN);
    copy_text(track->style, style, STYLE_LEN);
    track->rate = rate;
    track->zoom = 100;
    track->pan = 0;
    track->rot = 0;
    track->count = 0;
}

Track *store_find(Store *store, const char *id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->tracks[index].id, id) == 0) {
            return &store->tracks[index];
        }
    }
    return NULL;
}

int store_has(const Store *store, const char *id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->tracks[index].id, id) == 0) {
            return 1;
        }
    }
    return 0;
}

int store_add(Store *store, const Track *track) {
    if (store->count >= MAX_TRACKS || store_has(store, track->id)) {
        return 0;
    }
    store->tracks[store->count] = *track;
    store->count += 1;
    return 1;
}

int store_drop(Store *store, const char *id) {
    for (int index = 0; index < store->count; index += 1) {
        if (strcmp(store->tracks[index].id, id) == 0) {
            for (int move = index; move + 1 < store->count; move += 1) {
                store->tracks[move] = store->tracks[move + 1];
            }
            store->count -= 1;
            return 1;
        }
    }
    return 0;
}

int amplitude_ok(int value) {
    return value >= AMP_MIN && value <= AMP_MAX;
}
