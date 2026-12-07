#include "app.h"

void hist_clear(History *hist) {
    hist->count = 0;
}

int hist_push(History *hist, const Frame *frame) {
    int next = 0;
    Frame *grown = NULL;
    if (hist->count >= hist->cap) {
        next = hist->cap * 2;
        if (next < 8) {
            next = 8;
        }
        grown = (Frame *)realloc(hist->frames, (size_t)next * sizeof(Frame));
        if (grown == NULL) {
            return 0;
        }
        hist->frames = grown;
        hist->cap = next;
    }
    hist->frames[hist->count] = *frame;
    hist->count += 1;
    return hist->count;
}

int hist_empty(const History *hist) {
    return hist->count == 0;
}

int hist_undo(History *hist, Store *store, char *op_out, int op_len) {
    Frame frame;
    Character *ch = NULL;
    int idx = 0;
    int pos = 0;
    int i = 0;
    if (hist->count == 0) {
        return 0;
    }
    hist->count -= 1;
    frame = hist->frames[hist->count];
    if (op_len > 0) {
        size_t len = strlen(frame.op);
        if ((int)len >= op_len) {
            len = (size_t)(op_len - 1);
        }
        memcpy(op_out, frame.op, len);
        op_out[len] = '\0';
    }
    if (strcmp(frame.op, "CREATE") == 0) {
        pos = store_index_of(store, frame.cid);
        if (pos >= 0) {
            store_remove_at(store, pos, NULL);
        }
        return 1;
    }
    if (strcmp(frame.op, "DEL") == 0) {
        if (frame.has_snap) {
            store_insert_at(store, frame.pos, &frame.snap);
        }
        return 1;
    }
    ch = store_lookup(store, frame.cid);
    if (ch == NULL) {
        return 1;
    }
    if (strcmp(frame.op, "SET") == 0) {
        idx = attr_index(frame.attr);
        if (idx >= 0) {
            *attr_slot(ch, idx) = frame.prev;
        }
        return 1;
    }
    if (strcmp(frame.op, "EQUIP") == 0) {
        for (i = 0; i < ch->eqcount; i += 1) {
            if (strcmp(ch->equipped[i], frame.item) == 0) {
                for (pos = i; pos < ch->eqcount - 1; pos += 1) {
                    memcpy(ch->equipped[pos], ch->equipped[pos + 1],
                           sizeof(ch->equipped[pos]));
                }
                ch->eqcount -= 1;
                break;
            }
        }
        return 1;
    }
    if (strcmp(frame.op, "LEVELUP") == 0) {
        ch->level = ch->level - frame.count;
        store->points = store->points + (long long)frame.count * 3;
        return 1;
    }
    return 1;
}

void hist_free(History *hist) {
    free(hist->frames);
    hist->frames = NULL;
    hist->count = 0;
    hist->cap = 0;
}
