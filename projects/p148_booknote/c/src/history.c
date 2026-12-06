#include "app.h"

static void put_str(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

static void push(Store *store, const Action *action) {
    if (store->hist_count >= MAX_HISTORY) {
        for (int i = 1; i < store->hist_count; i += 1) {
            store->history[i - 1] = store->history[i];
        }
        store->hist_count -= 1;
    }
    store->history[store->hist_count] = *action;
    store->hist_count += 1;
}

static void apply_inverse(Store *store, const Action *action) {
    if (action->kind == ACT_BOOK) {
        char bid[MAX_ID_LEN + 1];
        put_str(bid, sizeof(bid), action->bid);
        for (int i = store->note_count - 1; i >= 0; i -= 1) {
            if (strcmp(store->notes[i].bid, bid) == 0) {
                char victim[MAX_ID_LEN + 1];
                put_str(victim, sizeof(victim), store->notes[i].nid);
                drop_note(store, victim);
            }
        }
        drop_book(store, bid);
        int keep = 0;
        for (int i = 0; i < store->hist_count; i += 1) {
            if (strcmp(store->history[i].bid, bid) == 0) {
                continue;
            }
            store->history[keep] = store->history[i];
            keep += 1;
        }
        store->hist_count = keep;
    } else if (action->kind == ACT_NOTE) {
        drop_note(store, action->nid);
    } else if (action->kind == ACT_REVISE) {
        int at = note_index(store, action->nid);
        if (at >= 0) {
            store->notes[at].words = action->old_words;
            put_str(store->notes[at].tag, sizeof(store->notes[at].tag), action->old_tag);
        }
    } else if (action->kind == ACT_DEL) {
        if (note_index(store, action->nid) < 0 && store->note_count < MAX_NOTES) {
            add_note(store, &action->saved);
        }
    }
}

void record_book(Store *store, const Book *book) {
    Action action;
    action.kind = ACT_BOOK;
    put_str(action.bid, sizeof(action.bid), book->bid);
    action.nid[0] = '\0';
    action.old_words = 0;
    action.old_tag[0] = '\0';
    memset(&action.saved, 0, sizeof(action.saved));
    push(store, &action);
}

void record_note(Store *store, const Note *note) {
    Action action;
    action.kind = ACT_NOTE;
    put_str(action.bid, sizeof(action.bid), note->bid);
    put_str(action.nid, sizeof(action.nid), note->nid);
    action.old_words = 0;
    action.old_tag[0] = '\0';
    action.saved = *note;
    push(store, &action);
}

void record_revise(Store *store, const Note *note, int old_words, const char *old_tag) {
    Action action;
    action.kind = ACT_REVISE;
    put_str(action.bid, sizeof(action.bid), note->bid);
    put_str(action.nid, sizeof(action.nid), note->nid);
    action.old_words = old_words;
    put_str(action.old_tag, sizeof(action.old_tag), old_tag);
    action.saved = *note;
    push(store, &action);
}

void record_del(Store *store, const Note *note) {
    Action action;
    action.kind = ACT_DEL;
    put_str(action.bid, sizeof(action.bid), note->bid);
    put_str(action.nid, sizeof(action.nid), note->nid);
    action.old_words = 0;
    action.old_tag[0] = '\0';
    action.saved = *note;
    push(store, &action);
}

int undo(Store *store, int k) {
    int target = k;
    if (target > store->hist_count) {
        target = store->hist_count;
    }
    int steps = 0;
    while (steps < target && store->hist_count > 0) {
        Action action = store->history[store->hist_count - 1];
        store->hist_count -= 1;
        apply_inverse(store, &action);
        steps += 1;
    }
    return steps;
}

int history_depth(const Store *store) {
    return store->hist_count;
}
