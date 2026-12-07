#include "app.h"

void cmd_undo(Store *st, const Tokens *t) {
    if (t->count != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    int steps = 0;
    const char *code = parse_count_tok(t->tok[1], MAX_STEPS, &steps);
    if (code != NULL) {
        printf("ERR %s\n", code);
        return;
    }
    int applied = 0;
    while (applied < steps) {
        Record rec;
        if (!store_pop_history(st, &rec)) {
            break;
        }
        if (rec.op == OP_ADD) {
            Entry dropped;
            store_remove(st, rec.eid, &dropped);
        } else if (rec.op == OP_DEL) {
            store_insert(st, &rec.prev);
        } else if (rec.op == OP_SET) {
            Entry *target = store_find(st, rec.eid);
            if (target != NULL) {
                entry_copy(target, &rec.prev);
                st->seq += 1;
            }
        }
        applied += 1;
    }
    printf("OK UNDO %d %d\n", applied, store_count(st));
}
