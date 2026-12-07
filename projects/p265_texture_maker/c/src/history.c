#include "app.h"

void history_init(History *history) {
    history->frames = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_clear(History *history) {
    for (int i = 0; i < history->count; i += 1) {
        free(history->frames[i].grid);
        history->frames[i].grid = NULL;
    }
    free(history->frames);
    history->frames = NULL;
    history->count = 0;
    history->capacity = 0;
}

void history_push(History *history, const Canvas *canvas) {
    int total = canvas_pixels(canvas);
    if (history->count >= UNDO_CAP) {
        free(history->frames[0].grid);
        for (int i = 1; i < history->count; i += 1) {
            history->frames[i - 1] = history->frames[i];
        }
        history->count -= 1;
    }
    if (history->count >= history->capacity) {
        int next = history->capacity == 0 ? 8 : history->capacity * 2;
        Frame *grown = (Frame *)realloc(history->frames, sizeof(Frame) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        history->frames = grown;
        history->capacity = next;
    }
    Frame *frame = &history->frames[history->count];
    frame->grid = (int *)malloc(sizeof(int) * (size_t)total);
    if (frame->grid == NULL) {
        return;
    }
    memcpy(frame->grid, canvas->grid, sizeof(int) * (size_t)total);
    frame->width = canvas->width;
    frame->height = canvas->height;
    history->count += 1;
}

int history_depth(const History *history) {
    return history->count;
}

int history_undo(History *history, Canvas *canvas, int steps) {
    int restored = 0;
    while (restored < steps && history->count > 0) {
        history->count -= 1;
        Frame *frame = &history->frames[history->count];
        if (canvas->grid != NULL) {
            free(canvas->grid);
        }
        canvas->grid = frame->grid;
        canvas->width = frame->width;
        canvas->height = frame->height;
        frame->grid = NULL;
        restored += 1;
    }
    return restored;
}
