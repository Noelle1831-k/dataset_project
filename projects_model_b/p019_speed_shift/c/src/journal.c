#include "common.h"

static JournalEntry g_log[MAX_JOURNAL];

void jrn_init(Journal *jrn)
{
    jrn->count = 0;
}

int jrn_record(Journal *jrn, const char *race, const char *car, int64_t tick,
               const Race *race_src)
{
    JournalEntry *entry;
    int index;

    if (jrn->count >= MAX_JOURNAL) {
        return 0;
    }
    entry = &g_log[jrn->count];
    memset(entry, 0, sizeof(*entry));
    strncpy(entry->race, race, (size_t)ID_MAX);
    strncpy(entry->car, car, (size_t)ID_MAX);
    entry->tick = tick;
    entry->entrant_count = race_src->entrant_count;
    for (index = 0; index < race_src->entrant_count; index++) {
        entry->entrants[index] = race_src->entrants[index];
    }
    jrn->count++;
    return 1;
}

int jrn_rewind(Journal *jrn, const char *race_id, JournalEntry *out)
{
    int index;

    for (index = jrn->count - 1; index >= 0; index--) {
        if (strcmp(g_log[index].race, race_id) == 0) {
            int cursor;
            *out = g_log[index];
            for (cursor = index; cursor + 1 < jrn->count; cursor++) {
                g_log[cursor] = g_log[cursor + 1];
            }
            jrn->count--;
            return 1;
        }
    }
    return 0;
}

int jrn_depth(const Journal *jrn)
{
    return jrn->count;
}
