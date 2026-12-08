#include "common.h"

StatusCode jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
    journal->entries = NULL;
    journal->capacity = 0;
    journal->count = 0;
    journal->has_base = 0;
    return ST_OK;
}

void jrn_free(Journal *journal) {
    free(journal->entries);
    journal->entries = NULL;
    journal->count = 0;
    journal->capacity = 0;
}

void jrn_start(Journal *journal, const Registry *repo, const Config *config) {
    journal->base.repo = *repo;
    journal->base.config = *config;
    snprintf(journal->base.label, sizeof(journal->base.label), "BASE");
    journal->has_base = 1;
}

static StatusCode ensure_capacity(Journal *journal) {
    if (journal->count < journal->capacity) return ST_OK;
    int capacity = journal->capacity == 0 ? JOURNAL_BASE_CAP : journal->capacity * 2;
    if (capacity > 4096) return ST_INTERNAL;
    Snapshot *entries = realloc(journal->entries, sizeof(Snapshot) * (size_t)capacity);
    if (entries == NULL) return ST_INTERNAL;
    journal->entries = entries;
    journal->capacity = capacity;
    return ST_OK;
}

StatusCode jrn_record(Journal *journal, const Registry *repo, const Config *config,
                      const char *label) {
    StatusCode status = ensure_capacity(journal);
    if (status != ST_OK) return status;
    Snapshot *slot = &journal->entries[journal->count];
    slot->repo = *repo;
    slot->config = *config;
    snprintf(slot->label, sizeof(slot->label), "%s", label);
    journal->count += 1;
    return ST_OK;
}

int jrn_depth(const Journal *journal) { return journal->count; }

StatusCode jrn_rollback(Journal *journal, int count, Registry *out_repo, Config *out_config,
                        bool *changed) {
    *changed = false;
    if (count < 0 || count > journal->count) return ST_RANGE;
    if (!journal->has_base) return ST_INTERNAL;
    if (count == 0) return ST_OK;
    Snapshot *chosen = NULL;
    if (count == journal->count) {
        chosen = &journal->base;
        journal->count = 0;
    } else {
        int keep = journal->count - count - 1;
        chosen = &journal->entries[keep];
        journal->count = keep + 1;
    }
    *out_repo = chosen->repo;
    *out_config = chosen->config;
    *changed = true;
    return ST_OK;
}
