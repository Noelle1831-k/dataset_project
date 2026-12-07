#include "app.h"

int rank_colors(const Store *store, int top_k, int out[]) {
    int scores[MAX_COLOR];
    int colors[MAX_COLOR];
    int size = 0;
    int color;
    for (color = 1; color <= MAX_COLOR; color += 1) {
        Coord cells[MAX_DIM * MAX_DIM];
        int count = store_color_cells(store, color, cells);
        if (count > 0) {
            scores[size] = count;
            colors[size] = color;
            size += 1;
        }
    }
    int i;
    for (i = 1; i < size; i += 1) {
        int key_score = scores[i];
        int key_color = colors[i];
        int j = i - 1;
        while (j >= 0) {
            bool better = scores[j] < key_score;
            bool tie = scores[j] == key_score && colors[j] > key_color;
            if (better || tie) {
                scores[j + 1] = scores[j];
                colors[j + 1] = colors[j];
                j -= 1;
            } else {
                break;
            }
        }
        scores[j + 1] = key_score;
        colors[j + 1] = key_color;
    }
    int limit = top_k;
    if (limit > size) {
        limit = size;
    }
    for (i = 0; i < limit; i += 1) {
        out[i] = colors[i];
    }
    return limit;
}

void format_top(const Store *store, int top_k, char out[], size_t cap) {
    int picked[MAX_COLOR];
    int count = rank_colors(store, top_k, picked);
    if (count == 0) {
        snprintf(out, cap, "-");
        return;
    }
    size_t used = 0;
    int i;
    for (i = 0; i < count; i += 1) {
        if (i > 0 && used + 1 < cap) {
            out[used] = ',';
            used += 1;
        }
        snprintf(out + used, cap - used, "%d", picked[i]);
        used += strlen(out + used);
        if (used >= cap) {
            break;
        }
    }
}
