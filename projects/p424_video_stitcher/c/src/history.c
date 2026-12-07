#include "app.h"

int hist_init(History *hist, int limit) {
    hist->count = 0;
    hist->limit = limit;
    hist->frames = (Frame *)calloc((size_t)limit, sizeof(Frame));
    if (hist->frames == NULL) {
        hist->limit = 0;
        return 0;
    }
    return 1;
}

void hist_push(History *hist, const Store *st, const char *kind, const char *tag) {
    Frame *frame;
    if (hist->frames == NULL || hist->limit <= 0) {
        return;
    }
    if (hist->count >= hist->limit) {
        for (int i = 0; i + 1 < hist->count; i += 1) {
            hist->frames[i] = hist->frames[i + 1];
        }
        hist->count -= 1;
    }
    frame = &hist->frames[hist->count];
    frame->count = st->count;
    for (int i = 0; i < st->count; i += 1) {
        frame->clips[i] = st->clips[i];
    }
    snprintf(frame->kind, sizeof(frame->kind), "%s", kind);
    snprintf(frame->tag, MAX_ID, "%s", tag);
    hist->count += 1;
}

void hist_undo(History *hist, Store *st, char *out) {
    Frame *frame;
    if (hist->count <= 0) {
        snprintf(out, OUT_SIZE, "OK empty");
        return;
    }
    frame = &hist->frames[hist->count - 1];
    st->count = frame->count;
    for (int i = 0; i < frame->count; i += 1) {
        st->clips[i] = frame->clips[i];
    }
    st->version += 1;
    snprintf(out, OUT_SIZE, "OK undo %s %s", frame->kind, frame->tag);
    hist->count -= 1;
}

int hist_depth(const History *hist) {
    return hist->count;
}

void hist_clear(History *hist) {
    hist->count = 0;
}

int replay_forward(Store *st, const char *kind, const char *tag, char *log, int logcap) {
    int used = (int)strlen(log);
    if (strcmp(kind, "DEL") == 0) {
        store_remove(st, tag);
    }
    if (used < logcap - (int)strlen(kind) - (int)strlen(tag) - 2) {
        snprintf(log + used, (size_t)(logcap - used), "%s:%s\n", kind, tag);
        used = (int)strlen(log);
    }
    return used;
}

int trim_history(History *hist, int keep) {
    int dropped = 0;
    while (hist->count > keep) {
        for (int i = 0; i + 1 < hist->count; i += 1) {
            hist->frames[i] = hist->frames[i + 1];
        }
        hist->count -= 1;
        dropped += 1;
    }
    return dropped;
}
