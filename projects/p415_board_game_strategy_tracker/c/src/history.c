#include "app.h"

void hist_reset(History *hist) {
    hist->records = NULL;
    hist->count = 0;
    hist->cap = 0;
}

void hist_free(History *hist) {
    free(hist->records);
    hist_reset(hist);
}

void hist_record(History *hist, int op, const Play *play) {
    if (hist->count >= hist->cap) {
        int next = hist->cap == 0 ? 64 : hist->cap * 2;
        Record *grown = (Record *)realloc(hist->records,
                                          sizeof(Record) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        hist->records = grown;
        hist->cap = next;
    }
    hist->records[hist->count].op = op;
    hist->records[hist->count].play = *play;
    hist->count += 1;
}

int hist_depth(const History *hist) {
    return hist->count;
}

int apply_inverse(Store *st, const Record *record) {
    int idx = 0;
    if (record->op == OP_ADD) {
        idx = store_index_of(st, record->play.id);
        if (idx < 0) {
            return 0;
        }
        store_remove_at(st, idx);
        return 1;
    }
    if (record->op == OP_UPD) {
        idx = store_index_of(st, record->play.id);
        if (idx < 0) {
            return 0;
        }
        st->plays[idx].points = record->play.points;
        st->plays[idx].risk = record->play.risk;
        return 1;
    }
    if (record->op == OP_DEL) {
        if (store_has(st, record->play.id)) {
            return 0;
        }
        if (store_at_capacity(st)) {
            return 0;
        }
        store_insert(st, &record->play);
        return 1;
    }
    return 0;
}

bool undo_apply(Store *st, History *hist, long long k, long long *reverted) {
    long long remaining = k;
    *reverted = 0;
    if (k < 1 || k > (long long)hist_depth(hist)) {
        return false;
    }
    while (remaining > 0) {
        if (hist->count == 0) {
            break;
        }
        hist->count -= 1;
        *reverted += (long long)apply_inverse(st, &hist->records[hist->count]);
        remaining -= 1;
    }
    return true;
}

void do_undo(Store *st, History *hist, char fields[][FIELD_MAX], int n) {
    long long k = 0;
    long long reverted = 0;
    if (n != 2) {
        print_err("SYNTAX");
        return;
    }
    if (!parse_int(fields[1], &k)) {
        print_err("ARG");
        return;
    }
    if (k < 1 || k > 100000) {
        print_err("RANGE");
        return;
    }
    if (!undo_apply(st, hist, k, &reverted)) {
        print_err("UNDO");
        return;
    }
    printf("OK UNDO %lld\n", reverted);
}
