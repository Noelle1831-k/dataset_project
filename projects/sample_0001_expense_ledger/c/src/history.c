#include "app.h"

void history_push(LedgerStore *eng, bool is_add, int64_t eid) {
    if (eng->undo_len == eng->undo_cap) {
        size_t ncap = eng->undo_cap ? eng->undo_cap * 2 : 32;
        UndoAction *narr = realloc(eng->undo_stack, ncap * sizeof(UndoAction));
        if (!narr) {
            exit(1);
        }
        eng->undo_stack = narr;
        eng->undo_cap = ncap;
    }
    eng->undo_stack[eng->undo_len].is_add = is_add;
    eng->undo_stack[eng->undo_len].expense_id = eid;
    eng->undo_len += 1;
}

void history_revert_last(LedgerStore *eng) {
    if (eng->undo_len == 0) {
        puts("ERR EMPTY_UNDO");
        return;
    }
    eng->undo_len -= 1;
    UndoAction act = eng->undo_stack[eng->undo_len];
    if (act.expense_id < 1 || (size_t)act.expense_id > eng->exp_len) {
        puts("ERR NOT_FOUND");
        return;
    }
    Expense *e = &eng->expenses[act.expense_id - 1];
    if (act.is_add) {
        e->active = false;
        store_apply_delta(eng, e->category, -e->cents, -1);
        printf("OK UNDO ADD %" PRId64 "\n", e->id);
    } else {
        e->active = true;
        store_apply_delta(eng, e->category, e->cents, 1);
        printf("OK UNDO DEL %" PRId64 "\n", e->id);
    }
}
