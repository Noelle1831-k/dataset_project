#include "app.h"

static Rec *hist_slot(Store *s) {
    if (s->histLen >= MAX_HIST) {
        return NULL;
    }
    Rec *rec = &s->hist[s->histLen];
    s->histLen += 1;
    return rec;
}

void hist_push_add(Store *s, const Entity *ent) {
    Rec *rec = hist_slot(s);
    if (rec == NULL) {
        return;
    }
    rec->op = 0;
    rec->ent = *ent;
    rec->had = 0;
    rec->oldLimit = 0;
}

void hist_push_update(Store *s, const Entity *before) {
    Rec *rec = hist_slot(s);
    if (rec == NULL) {
        return;
    }
    rec->op = 1;
    rec->ent = *before;
    rec->had = 0;
    rec->oldLimit = 0;
}

void hist_push_del(Store *s, const Entity *before) {
    Rec *rec = hist_slot(s);
    if (rec == NULL) {
        return;
    }
    rec->op = 2;
    rec->ent = *before;
    rec->had = 0;
    rec->oldLimit = 0;
}

void hist_push_limit(Store *s, const char *cat, long long old, int had) {
    Rec *rec = hist_slot(s);
    if (rec == NULL) {
        return;
    }
    rec->op = 3;
    snprintf(rec->cat, CAT_MAX, "%s", cat);
    rec->oldLimit = old;
    rec->had = had;
    rec->ent.used = 0;
}

int hist_undo(Store *s, int n) {
    int applied = 0;
    while (applied < n && s->histLen > 0) {
        s->histLen -= 1;
        Rec *rec = &s->hist[s->histLen];
        if (rec->op == 0) {
            store_remove(s, rec->ent.eid);
        } else if (rec->op == 1) {
            Entity *slot = entity_find(s, rec->ent.eid);
            if (slot != NULL) {
                *slot = rec->ent;
                slot->used = 1;
            } else {
                store_insert(s, &rec->ent);
            }
        } else if (rec->op == 2) {
            store_insert(s, &rec->ent);
        } else if (rec->op == 3) {
            if (rec->had != 0) {
                limit_set(s, rec->cat, rec->oldLimit);
            } else {
                limit_set(s, rec->cat, 0);
            }
        }
        applied += 1;
    }
    return applied;
}
