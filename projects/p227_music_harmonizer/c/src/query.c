#include "app.h"

static int compare_id(const void *left, const void *right) {
    const Track *first = *(const Track *const *)left;
    const Track *second = *(const Track *const *)right;
    return strcmp(first->id, second->id);
}

void track_line(const Track *track, char *buffer, size_t size) {
    snprintf(buffer, size, "TRACK %s %s %s %d %d %d %d %d", track->id,
             root_name(track->root), mode_name(track->mode), track->tempo,
             track->level, track->note_count, track->harmony_count,
             track->score);
}

void query_all(Store *store) {
    Track *ordered[MAX_TRACKS];
    int index = 0;
    while (index < store->count) {
        ordered[index] = &store->tracks[index];
        index += 1;
    }
    qsort(ordered, (size_t)store->count, sizeof(Track *), compare_id);
    char line[256];
    index = 0;
    while (index < store->count) {
        track_line(ordered[index], line, sizeof(line));
        printf("%s\n", line);
        index += 1;
    }
    printf("TOTAL %d\n", store->count);
}

void query_filter(Store *store, int minimum) {
    Track *selected[MAX_TRACKS];
    int count = 0;
    int index = 0;
    while (index < store->count) {
        if (store->tracks[index].level >= minimum) {
            selected[count] = &store->tracks[index];
            count += 1;
        }
        index += 1;
    }
    qsort(selected, (size_t)count, sizeof(Track *), compare_id);
    char line[256];
    index = 0;
    while (index < count) {
        track_line(selected[index], line, sizeof(line));
        printf("%s\n", line);
        index += 1;
    }
    printf("TOTAL %d\n", count);
}

int query_show(Store *store, const char *track_id) {
    Track *track = store_find(store, track_id);
    if (track == NULL) {
        return 0;
    }
    char line[256];
    track_line(track, line, sizeof(line));
    printf("%s\n", line);
    printf("NOTES ");
    if (track->note_count == 0) {
        printf("NONE");
    } else {
        int index = 0;
        while (index < track->note_count) {
            if (index > 0) {
                printf(",");
            }
            printf("%d/%d", track->notes[index].pitch,
                   track->notes[index].duration);
            index += 1;
        }
    }
    printf("\nHARMONY ");
    if (track->harmony_count == 0) {
        printf("NONE");
    } else {
        int index = 0;
        while (index < track->harmony_count) {
            if (index > 0) {
                printf(",");
            }
            printf("%d/%d", track->harmony[index].pitch,
                   track->harmony[index].duration);
            index += 1;
        }
    }
    printf("\nEND\n");
    return 1;
}
