#include "app.h"

void history_init(History *history) {
    history->snapshots = (int **)calloc((size_t)MAX_HISTORY, sizeof(int *));
    history->depth = 0;
    history->cell_count = 0;
}

void history_bind(History *history, int cell_count) {
    history_clear(history);
    history->cell_count = cell_count;
}

void history_clear(History *history) {
    for (int i = 0; i < history->depth; i += 1) {
        free(history->snapshots[i]);
        history->snapshots[i] = NULL;
    }
    history->depth = 0;
}

void history_push(History *history, const Canvas *canvas) {
    int total = canvas->width * canvas->height;
    if (history->cell_count != total) {
        history->cell_count = total;
        history_clear(history);
    }
    if (history->depth >= MAX_HISTORY) {
        free(history->snapshots[0]);
        for (int i = 1; i < MAX_HISTORY; i += 1) {
            history->snapshots[i - 1] = history->snapshots[i];
        }
        history->depth -= 1;
    }
    int *copy = (int *)malloc((size_t)total * sizeof(int));
    if (copy == NULL) {
        return;
    }
    for (int i = 0; i < total; i += 1) {
        copy[i] = canvas->cells[i];
    }
    history->snapshots[history->depth] = copy;
    history->depth += 1;
}

int history_depth(const History *history) {
    return history->depth;
}

int history_undo(History *history, Canvas *canvas, long long steps, const char **err) {
    if (canvas == NULL) {
        *err = "NOINIT";
        return 0;
    }
    if (steps <= 0) {
        *err = "VALUE";
        return 0;
    }
    if (steps > (long long)history->depth) {
        *err = "UNDO";
        return 0;
    }
    int target = history->depth - (int)steps;
    if (!canvas_fill_from(canvas, history->snapshots[target])) {
        *err = "UNDO";
        return 0;
    }
    for (int i = history->depth - 1; i >= target; i -= 1) {
        free(history->snapshots[i]);
        history->snapshots[i] = NULL;
    }
    history->depth = target;
    return 1;
}
