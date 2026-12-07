#include "common.h"

static int jrn_reserve(JournalLog *journal, size_t need)
{
    JournalEntry *grown;
    size_t cap = journal->cap ? journal->cap : 8;
    if (need <= journal->cap) {
        return 1;
    }
    while (cap < need) {
        cap *= 2;
    }
    grown = (JournalEntry *)realloc(journal->items, cap * sizeof(JournalEntry));
    if (!grown) {
        return 0;
    }
    journal->items = grown;
    journal->cap = cap;
    return 1;
}

void jrn_init(JournalLog *journal)
{
    memset(journal, 0, sizeof(*journal));
}

int64_t jrn_size(const JournalLog *journal)
{
    return (int64_t)journal->len;
}

StatusCode jrn_record_create(JournalLog *journal, const char *pid)
{
    JournalEntry *entry;
    if (!jrn_reserve(journal, journal->len + 1)) {
        return ST_EMPTY;
    }
    entry = &journal->items[journal->len];
    memset(entry, 0, sizeof(*entry));
    entry->created = 1;
    snprintf(entry->pid, sizeof(entry->pid), "%s", pid);
    journal->len += 1;
    return ST_OK;
}

StatusCode jrn_record_mutation(JournalLog *journal, const char *pid,
                               const Snapshot *snap)
{
    JournalEntry *entry;
    if (!jrn_reserve(journal, journal->len + 1)) {
        return ST_EMPTY;
    }
    entry = &journal->items[journal->len];
    memset(entry, 0, sizeof(*entry));
    entry->created = 0;
    snprintf(entry->pid, sizeof(entry->pid), "%s", pid);
    entry->snap = *snap;
    journal->len += 1;
    return ST_OK;
}

StatusCode jrn_undo(JournalLog *journal, Registry *reg, int64_t n)
{
    int64_t step;
    for (step = 0; step < n; step++) {
        JournalEntry entry;
        Project *project;
        if (journal->len == 0) {
            return ST_EMPTY;
        }
        journal->len -= 1;
        entry = journal->items[journal->len];
        project = reg_get(reg, entry.pid);
        if (entry.created) {
            if (project) {
                reg_remove(reg, entry.pid);
            }
        } else if (project) {
            dom_restore(project, &entry.snap);
        }
    }
    return ST_OK;
}

void jrn_free(JournalLog *journal)
{
    free(journal->items);
    journal->items = NULL;
    journal->len = 0;
    journal->cap = 0;
}
