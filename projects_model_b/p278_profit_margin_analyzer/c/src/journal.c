#include "common.h"

void jrn_init(Journal *journal) {
    journal->count = 0;
}

size_t jrn_count(const Journal *journal) {
    return journal->count;
}

void jrn_record_register(Journal *journal, const Entity *entity) {
    JournalEntry *entry = &journal->entries[journal->count];
    entry->kind = JE_REGISTER;
    entry->new_entity = *entity;
    entry->has_old = false;
    entry->has_new = true;
    journal->count += 1;
}

void jrn_record_update(Journal *journal, const Entity *old_entity, const Entity *new_entity) {
    JournalEntry *entry = &journal->entries[journal->count];
    entry->kind = JE_UPDATE;
    entry->old_entity = *old_entity;
    entry->new_entity = *new_entity;
    entry->has_old = true;
    entry->has_new = true;
    journal->count += 1;
}

void jrn_record_remove(Journal *journal, const Entity *entity) {
    JournalEntry *entry = &journal->entries[journal->count];
    entry->kind = JE_REMOVE;
    entry->old_entity = *entity;
    entry->has_old = true;
    entry->has_new = false;
    journal->count += 1;
}

StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps) {
    size_t start;
    if (steps <= 0 || (size_t)steps > journal->count) {
        return ST_ROLLBACK;
    }
    start = journal->count - (size_t)steps;
    for (size_t index = journal->count; index > start; --index) {
        JournalEntry *entry = &journal->entries[index - 1];
        if (entry->kind == JE_REGISTER) {
            if (!reg_remove(registry, entry->new_entity.id)) {
                return ST_ROLLBACK;
            }
        } else if (entry->kind == JE_UPDATE) {
            if (!reg_replace(registry, &entry->old_entity)) {
                return ST_ROLLBACK;
            }
        } else if (!reg_add(registry, &entry->old_entity)) {
            return ST_ROLLBACK;
        }
    }
    journal->count = start;
    return ST_OK;
}
