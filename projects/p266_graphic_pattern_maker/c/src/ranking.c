#include "app.h"

int histogram_counts(const Canvas *canvas, int counts[COLOR_SLOTS]) {
    for (int i = 0; i < COLOR_SLOTS; i += 1) {
        counts[i] = 0;
    }
    if (canvas == NULL) {
        return 0;
    }
    int total = canvas->width * canvas->height;
    for (int i = 0; i < total; i += 1) {
        int value = canvas->cells[i];
        if (value <= 0 || value >= COLOR_SLOTS) {
            continue;
        }
        counts[value] += 1;
    }
    int used = 0;
    for (int i = 1; i < COLOR_SLOTS; i += 1) {
        if (counts[i] > 0) {
            used += 1;
        }
    }
    return used;
}

void rank_colors(const int counts[COLOR_SLOTS], int colors[COLOR_SLOTS],
                 int values[COLOR_SLOTS], int *total) {
    int used = 0;
    for (int i = 1; i < COLOR_SLOTS; i += 1) {
        if (counts[i] > 0) {
            colors[used] = i;
            values[used] = counts[i];
            used += 1;
        }
    }
    for (int i = 1; i < used; i += 1) {
        int key_color = colors[i];
        int key_value = values[i];
        int j = i - 1;
        while (j >= 0) {
            int swap = 0;
            if (values[j] < key_value) {
                swap = 1;
            } else if (values[j] == key_value && colors[j] > key_color) {
                swap = 1;
            }
            if (swap == 0) {
                break;
            }
            colors[j + 1] = colors[j];
            values[j + 1] = values[j];
            j -= 1;
        }
        colors[j + 1] = key_color;
        values[j + 1] = key_value;
    }
    *total = used;
}

void rank_line(const int counts[COLOR_SLOTS], char *buf, int size) {
    int colors[COLOR_SLOTS];
    int values[COLOR_SLOTS];
    int used = 0;
    rank_colors(counts, colors, values, &used);
    int limit = used;
    if (limit > 3) {
        limit = 3;
    }
    if (limit == 0) {
        snprintf(buf, (size_t)size, "RANK none");
        return;
    }
    int written = snprintf(buf, (size_t)size, "RANK ");
    for (int i = 0; i < limit; i += 1) {
        if (written < 0) {
            return;
        }
        if (i > 0) {
            written += snprintf(buf + written, (size_t)(size - written), " ");
        }
        if (written >= size) {
            return;
        }
        written += snprintf(buf + written, (size_t)(size - written),
                            "%d:%d", colors[i], values[i]);
    }
}
