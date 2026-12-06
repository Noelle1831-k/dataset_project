#include "app.h"

long history_apply(Engine *eng, long k) {
    long applied = 0;
    while (applied < k && eng->stack_count > 0) {
        HistoryRecord rec = eng->stack[eng->stack_count - 1];
        eng->stack_count--;
        if (strcmp(rec.op, "ADD") == 0) {
            int at = store_find_index(eng, rec.id);
            if (at >= 0) {
                store_entry_erase(eng, at);
            }
            if (rec.id < eng->next_hint) {
                eng->next_hint = rec.id;
            }
        } else {
            int at = store_find_index(eng, rec.id);
            Entry *target = slot_for(eng, rec.id);
            if (target != NULL) {
                if (at >= 0) {
                    store_entry_release(&eng->entries[at]);
                    target = &eng->entries[at];
                }
                *target = rec.before;
                rec.before.text = NULL;
                rec.before.history = NULL;
                rec.before.report.items = NULL;
            }
        }
        if (rec.has_before) {
            store_entry_release(&rec.before);
        }
        applied += 1;
    }
    return applied;
}
