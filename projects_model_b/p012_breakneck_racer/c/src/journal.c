#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const char *kind, const char *car_id,
                const Car *previous, int result_count) {
    if (journal->count >= JRN_MAX_ACTIONS) {
        memmove(&journal->actions[0], &journal->actions[1],
                sizeof(JournalAction) * (size_t)(JRN_MAX_ACTIONS - 1));
        journal->count--;
    }
    JournalAction *action = &journal->actions[journal->count];
    memset(action, 0, sizeof(*action));
    snprintf(action->kind, sizeof(action->kind), "%s", kind);
    snprintf(action->car_id, sizeof(action->car_id), "%s", car_id);
    action->has_previous = previous != NULL;
    if (previous != NULL) {
        action->previous = *previous;
    }
    action->result_count = result_count;
    journal->count++;
}

int jrn_rollback(Journal *journal, int steps, Registry *reg, Error *err) {
    if (steps < 1 || steps > journal->count) {
        lex_error(err, "ROLLBACK");
        return -1;
    }
    for (int i = 0; i < steps; i++) {
        JournalAction *action = &journal->actions[journal->count - 1];
        if (action->has_previous) {
            reg_restore(reg, &action->previous);
        } else {
            reg_remove(reg, action->car_id);
        }
        reg_truncate(reg, action->result_count);
        journal->count--;
    }
    return journal->count;
}
