#include "app.h"

void mutation_add(Store *store, History *history, int id, const char *athlete,
                  const char *sport, int score, int frames, char *out, size_t cap) {
    if (!valid_athlete(athlete)) {
        buf_add(out, cap, "ERR ARGS");
        return;
    }
    if (store_contains(store, id)) {
        buf_add(out, cap, "ERR DUP_ID");
        return;
    }
    if (store_size(store) >= MAX_RECORDS) {
        buf_add(out, cap, "ERR STATE");
        return;
    }
    Record rec;
    rec.id = id;
    rec.score = score;
    rec.frames = frames;
    snprintf(rec.athlete, sizeof(rec.athlete), "%s", athlete);
    snprintf(rec.sport, sizeof(rec.sport), "%s", sport);
    if (!store_insert(store, &rec)) {
        buf_add(out, cap, "ERR STATE");
        return;
    }
    history_push_delete(history, id);
    buf_add(out, cap, "OK ADD %d", id);
}

void mutation_update(Store *store, History *history, int id, int score, int frames,
                     char *out, size_t cap) {
    Record *rec = store_get(store, id);
    if (rec == NULL) {
        buf_add(out, cap, "ERR NOT_FOUND");
        return;
    }
    history_push_update(history, id, rec->score, rec->frames);
    rec->score = score;
    rec->frames = frames;
    buf_add(out, cap, "OK UPDATE %d", id);
}

void mutation_delete(Store *store, History *history, int id, char *out, size_t cap) {
    Record *rec = store_get(store, id);
    if (rec == NULL) {
        buf_add(out, cap, "ERR NOT_FOUND");
        return;
    }
    Record snapshot = *rec;
    history_push_add(history, &snapshot);
    store_remove(store, id);
    buf_add(out, cap, "OK DEL %d", id);
}
