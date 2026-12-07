#include "app.h"

void history_init(UnitHistory *hist) {
    hist->log_count = 0;
    hist->conv_count = 0;
    hist->undone = 0;
}

bool history_push_define(UnitHistory *hist, const Unit *rec) {
    if (hist->log_count >= UNIT_CAP) {
        return false;
    }
    UndoEntry *entry = &hist->log[hist->log_count];
    entry->kind = 0;
    entry->rec = *rec;
    hist->log_count += 1;
    return true;
}

bool history_push_remove(UnitHistory *hist, const Unit *rec) {
    if (hist->log_count >= UNIT_CAP) {
        return false;
    }
    UndoEntry *entry = &hist->log[hist->log_count];
    entry->kind = 1;
    entry->rec = *rec;
    hist->log_count += 1;
    return true;
}

void history_record_conv(UnitHistory *hist, const char *src, const char *dst,
                         long long value, long long out) {
    if (hist->conv_count >= CONV_LIMIT) {
        int i = 0;
        while (i + 1 < hist->conv_count) {
            hist->convs[i] = hist->convs[i + 1];
            i += 1;
        }
        hist->conv_count -= 1;
    }
    ConvRecord *row = &hist->convs[hist->conv_count];
    strncpy(row->src, src, TOK_LEN - 1);
    row->src[TOK_LEN - 1] = '\0';
    strncpy(row->dst, dst, TOK_LEN - 1);
    row->dst[TOK_LEN - 1] = '\0';
    row->value = value;
    row->out = out;
    hist->conv_count += 1;
}

int history_undo(UnitHistory *hist, Store *store, int count) {
    int available = hist->log_count;
    int take = count > available ? available : count;
    int done = 0;
    while (done < take) {
        hist->log_count -= 1;
        UndoEntry *entry = &hist->log[hist->log_count];
        if (entry->kind == 0) {
            store_remove(store, entry->rec.name, NULL);
        } else {
            store_insert(store, entry->rec.name, entry->rec.dim, entry->rec.factor,
                         entry->rec.offset, false);
        }
        done += 1;
        hist->undone += 1;
    }
    return done;
}
