#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

void jrn_record(Journal *journal, const Panel *panel) {
    PanelJournal *entry = &journal->entries[panel->index];
    if (entry->count >= JOURNAL_DEPTH) {
        memmove(&entry->stack[0], &entry->stack[1],
                sizeof(Snapshot) * (size_t)(JOURNAL_DEPTH - 1));
        entry->count = JOURNAL_DEPTH - 1;
    }
    Snapshot *snapshot = &entry->stack[entry->count];
    snapshot->next_slot = panel->next_slot;
    snapshot->count = panel->count;
    memcpy(snapshot->placements, panel->placements,
           sizeof(Placement) * (size_t)panel->count);
    entry->count++;
}

int jrn_levels(const Journal *journal, int panel_index) {
    if (panel_index < 0 || panel_index >= MAX_PANELS) {
        return 0;
    }
    return journal->entries[panel_index].count;
}

StatusCode jrn_rollback(Journal *journal, Panel *panel, int steps) {
    PanelJournal *entry = &journal->entries[panel->index];
    if (steps < 1 || steps > entry->count) {
        return ST_NO_HISTORY;
    }
    Snapshot *snapshot = &entry->stack[entry->count - steps];
    panel->next_slot = snapshot->next_slot;
    panel->count = snapshot->count;
    memcpy(panel->placements, snapshot->placements,
           sizeof(Placement) * (size_t)snapshot->count);
    entry->count -= steps;
    return ST_OK;
}
