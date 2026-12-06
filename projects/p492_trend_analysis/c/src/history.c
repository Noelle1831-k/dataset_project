#include "app.h"

void hist_init(History *hist) {
    hist->frames = NULL;
    hist->count = 0;
    hist->cap = 0;
}

void hist_free(History *hist) {
    free(hist->frames);
    hist->frames = NULL;
    hist->count = 0;
    hist->cap = 0;
}

static int hist_grow(History *hist) {
    if (hist->count < hist->cap) {
        return 1;
    }
    size_t next = hist->cap == 0 ? 16 : hist->cap * 2;
    Frame *grown = (Frame *)realloc(hist->frames, next * sizeof(Frame));
    if (grown == NULL) {
        return 0;
    }
    hist->frames = grown;
    hist->cap = next;
    return 1;
}

void hist_push(History *hist, const Frame *frame) {
    if (frame == NULL) {
        return;
    }
    if (hist->count >= HISTORY_MAX) {
        size_t idx = 1;
        while (idx < hist->count) {
            hist->frames[idx - 1] = hist->frames[idx];
            idx += 1;
        }
        hist->count -= 1;
    }
    if (!hist_grow(hist)) {
        return;
    }
    hist->frames[hist->count] = *frame;
    hist->count += 1;
}

size_t hist_depth(History *hist) {
    return hist->count;
}

int hist_empty(History *hist) {
    return hist->count == 0;
}

int hist_pop(History *hist, Frame *out) {
    if (hist->count == 0) {
        return 0;
    }
    hist->count -= 1;
    *out = hist->frames[hist->count];
    return 1;
}

char *apply_inverse(Store *store, const Frame *frame) {
    if (frame == NULL) {
        return text_dup("ERR EMPTY");
    }
    if (frame->kind == FRAME_ADD) {
        store_remove(store, frame->id);
        return fmt_alloc("OK ADD-%s", frame->id);
    }
    if (frame->kind == FRAME_DEL) {
        store_restore(store, &frame->before);
        return fmt_alloc("OK DEL-%s", frame->id);
    }
    if (frame->kind == FRAME_UPD) {
        Item *current = store_get(store, frame->id);
        if (current == NULL) {
            store_restore(store, &frame->before);
        } else {
            current->score = frame->before.score;
            current->sent = frame->before.sent;
        }
        return fmt_alloc("OK UPD-%s", frame->id);
    }
    if (frame->kind == FRAME_VIEW) {
        Item *current = store_get(store, frame->id);
        if (current == NULL) {
            store_restore(store, &frame->before);
        } else {
            current->views = frame->before.views;
        }
        return fmt_alloc("OK VIEW-%s", frame->id);
    }
    return text_dup("ERR ARGS");
}

char *undo_cmd(Store *store, History *hist) {
    if (hist_empty(hist)) {
        return text_dup("ERR EMPTY");
    }
    Frame frame;
    if (!hist_pop(hist, &frame)) {
        return text_dup("ERR EMPTY");
    }
    char *inverse = apply_inverse(store, &frame);
    free(inverse);
    return fmt_alloc("OK UNDO %zu", hist_depth(hist));
}
