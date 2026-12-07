#include "common.h"

void jrn_init(Journal *jrn) {
    jrn->count = 0;
}

int jrn_record(Journal *jrn, const char *command, char args[][MAX_TOKEN], int argc) {
    if (jrn->count >= MAX_HISTORY) {
        return EC_FULL;
    }
    char *slot = jrn->entries[jrn->count];
    size_t used = (size_t)snprintf(slot, LEDGER_ENTRY_CAP, "%s", command);
    for (int i = 0; i < argc; i += 1) {
        if (used + 1 >= LEDGER_ENTRY_CAP) {
            break;
        }
        size_t written = (size_t)snprintf(slot + used, LEDGER_ENTRY_CAP - used, " %s", args[i]);
        used += written;
        if (used >= LEDGER_ENTRY_CAP) {
            used = LEDGER_ENTRY_CAP - 1;
            break;
        }
    }
    jrn->count += 1;
    return EC_NONE;
}

int jrn_truncate(Journal *jrn, int count) {
    if (count < 1 || count > jrn->count) {
        return EC_ROLLBACK_RANGE;
    }
    jrn->count -= count;
    return EC_NONE;
}
