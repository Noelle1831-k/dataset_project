#include "common.h"

static int jrn_reserve(Journal *journal)
{
    if (journal->size < journal->cap) {
        return 1;
    }
    size_t next = journal->cap == 0 ? 8 : journal->cap * 2;
    Entry *grown = (Entry *)realloc(journal->items, next * sizeof(Entry));
    if (grown == NULL) {
        return 0;
    }
    journal->items = grown;
    journal->cap = next;
    return 1;
}

static void jrn_append(Journal *journal, EntryKind kind, int64_t rid,
                       const Record *before, const Record *after)
{
    if (!jrn_reserve(journal)) {
        return;
    }
    Entry *slot = &journal->items[journal->size];
    memset(slot, 0, sizeof(*slot));
    slot->kind = kind;
    slot->rid = rid;
    if (before != NULL) {
        slot->has_before = true;
        slot->before = *before;
    }
    if (after != NULL) {
        slot->has_after = true;
        slot->after = *after;
    }
    journal->size++;
}

void jrn_init(Journal *journal)
{
    journal->items = NULL;
    journal->size = 0;
    journal->cap = 0;
}

void jrn_free(Journal *journal)
{
    free(journal->items);
    journal->items = NULL;
    journal->size = 0;
    journal->cap = 0;
}

void jrn_push_register(Journal *journal, const Record *after)
{
    jrn_append(journal, EK_REGISTER, after->rid, NULL, after);
}

void jrn_push_update(Journal *journal, const Record *before, const Record *after)
{
    jrn_append(journal, EK_UPDATE, after->rid, before, after);
}

void jrn_push_remove(Journal *journal, const Record *before)
{
    jrn_append(journal, EK_REMOVE, before->rid, before, NULL);
}

size_t jrn_depth(const Journal *journal)
{
    return journal->size;
}

static int jrn_invert(Registry *registry, const Entry *entry)
{
    if (entry->kind == EK_REGISTER) {
        return reg_remove(registry, entry->rid);
    }
    if (entry->kind == EK_UPDATE) {
        return entry->has_before ? reg_replace(registry, &entry->before) : 0;
    }
    if (entry->kind == EK_REMOVE) {
        return entry->has_before ? reg_add(registry, &entry->before) : 0;
    }
    return 0;
}

int jrn_rollback(Journal *journal, Registry *registry, int limit)
{
    int applied = 0;
    while (applied < limit && journal->size > 0) {
        Entry entry = journal->items[journal->size - 1];
        journal->size--;
        if (jrn_invert(registry, &entry)) {
            applied++;
        }
    }
    return applied;
}
