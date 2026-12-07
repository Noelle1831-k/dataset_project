#include "app.h"

void push_record(History *hist, const Record *rec) {
    int idx = 0;
    if (hist->count >= HISTORY_LIMIT) {
        for (idx = 1; idx < hist->count; ++idx) {
            hist->items[idx - 1] = hist->items[idx];
        }
        hist->count = HISTORY_LIMIT - 1;
    }
    hist->items[hist->count] = *rec;
    hist->count += 1;
}

void cmd_undo(Store *st, History *hist, char (*tokens)[TOKEN_LEN], int count) {
    Record rec;
    int at = 0;
    (void)tokens;
    if (count != 1) {
        printf("ERR ARG\n");
        return;
    }
    if (hist->count == 0) {
        printf("ERR EMPTY\n");
        return;
    }
    hist->count -= 1;
    rec = hist->items[hist->count];
    if (rec.op == OP_SUITE) {
        drop_suite(st, rec.sid);
        printf("OK UNDO SUITE\n");
        return;
    }
    if (rec.op == OP_CASE) {
        at = find_case(st, rec.item.cid);
        if (at >= 0) {
            int idx = 0;
            for (idx = at; idx < st->case_count - 1; ++idx) {
                st->cases[idx] = st->cases[idx + 1];
            }
            st->case_count -= 1;
        }
        printf("OK UNDO CASE\n");
        return;
    }
    if (rec.op == OP_UPDATE || rec.op == OP_DEL) {
        at = find_case(st, rec.item.cid);
        if (at >= 0) {
            st->cases[at] = rec.item;
        } else if (st->case_count < MAX_CASES) {
            st->cases[st->case_count] = rec.item;
            st->case_count += 1;
        }
        if (rec.op == OP_UPDATE) {
            printf("OK UNDO UPDATE\n");
        } else {
            printf("OK UNDO DEL\n");
        }
        return;
    }
    printf("ERR CMD\n");
}
