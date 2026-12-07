#include "app.h"

int all_predictions(Store *store, Prediction (*classifier)(const Track *),
                    QueryItem *out, int capacity) {
    int index = 0;
    int written = 0;
    for (index = 0; index < store->count && written < capacity; index += 1) {
        out[written].track = store->tracks[index];
        out[written].prediction = classifier(&store->tracks[index]);
        written += 1;
    }
    return written;
}

int matching(Store *store, const char *genre_filter,
             Prediction (*classifier)(const Track *), QueryItem *out, int capacity) {
    int index = 0;
    int written = 0;
    for (index = 0; index < store->count && written < capacity; index += 1) {
        Prediction prediction = classifier(&store->tracks[index]);
        if (strcmp(genre_filter, "ALL") == 0 ||
            strcmp(prediction.genre, genre_filter) == 0) {
            out[written].track = store->tracks[index];
            out[written].prediction = prediction;
            written += 1;
        }
    }
    return written;
}

void top_genre(Store *store, Prediction (*classifier)(const Track *),
               char *genre, int *count) {
    char names[8][16];
    int counts[8];
    int kinds = 0;
    int index = 0;
    for (index = 0; index < store->count; index += 1) {
        Prediction prediction = classifier(&store->tracks[index]);
        const char *name = prediction.genre;
        int found = 0;
        int cursor = 0;
        while (cursor < kinds) {
            if (strcmp(names[cursor], name) == 0) {
                counts[cursor] += 1;
                found = 1;
                break;
            }
            cursor += 1;
        }
        if (!found && kinds < 8) {
            int slot = kinds;
            while (slot > 0 && strcmp(names[slot - 1], name) > 0) {
                strcpy(names[slot], names[slot - 1]);
                counts[slot] = counts[slot - 1];
                slot -= 1;
            }
            strcpy(names[slot], name);
            counts[slot] = 1;
            kinds += 1;
        }
    }
    strcpy(genre, "NONE");
    *count = 0;
    for (index = 0; index < kinds; index += 1) {
        if (counts[index] > *count) {
            strcpy(genre, names[index]);
            *count = counts[index];
        }
    }
}
