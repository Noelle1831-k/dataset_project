#include "app.h"

int push_snapshot(Image *image) {
    if (image->history_count >= MAX_HISTORY) {
        return 0;
    }
    if (image->history_count == image->history_capacity) {
        int new_capacity = image->history_capacity == 0 ? 4 : image->history_capacity * 2;
        if (new_capacity > MAX_HISTORY) {
            new_capacity = MAX_HISTORY;
        }
        int **grown = (int **)realloc(image->history,
            (size_t)new_capacity * sizeof(int *));
        if (grown == NULL) {
            return 0;
        }
        image->history = grown;
        image->history_capacity = new_capacity;
    }
    int size = image->w * image->h;
    int *snapshot = (int *)malloc((size_t)size * sizeof(int));
    if (snapshot == NULL) {
        return 0;
    }
    memcpy(snapshot, image->pixels, (size_t)size * sizeof(int));
    image->history[image->history_count] = snapshot;
    image->history_count += 1;
    return 1;
}

int pop_snapshot(Image *image, int **snapshot) {
    if (image->history_count <= 0) {
        return 0;
    }
    image->history_count -= 1;
    *snapshot = image->history[image->history_count];
    image->history[image->history_count] = NULL;
    return 1;
}

int history_size(const Image *image) {
    return image->history_count;
}

void command_undo(Store *store, const char *ident) {
    Image *image = store_get(store, ident);
    if (image == NULL) {
        printf("ERR NO_IMAGE\n");
        return;
    }
    int *snapshot = NULL;
    if (!pop_snapshot(image, &snapshot)) {
        printf("ERR NO_UNDO\n");
        return;
    }
    free(image->pixels);
    image->pixels = snapshot;
    long long total = 0;
    for (int i = 0; i < image->w * image->h; i += 1) {
        total += image->pixels[i];
    }
    printf("OK %s %d %lld\n", ident, history_size(image), total);
}
