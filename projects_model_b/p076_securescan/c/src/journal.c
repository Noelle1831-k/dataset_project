#include "common.h"

static void copy_id(char *dst, const char *src)
{
    size_t len = strlen(src);
    if (len >= 17) {
        len = 16;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

void jrn_init(Journal *jrn)
{
    jrn->depth = 0;
}

void jrn_record_register(Journal *jrn, const char *scan_id)
{
    if (jrn->depth >= JRN_CAP) {
        return;
    }
    JournalEntry *entry = &jrn->entries[jrn->depth];
    memset(entry, 0, sizeof *entry);
    entry->kind = JRN_REGISTER;
    copy_id(entry->scan_id, scan_id);
    jrn->depth += 1;
}

void jrn_record_update(Journal *jrn, const char *scan_id, int64_t prev_risk,
                       int prev_status)
{
    if (jrn->depth >= JRN_CAP) {
        return;
    }
    JournalEntry *entry = &jrn->entries[jrn->depth];
    memset(entry, 0, sizeof *entry);
    entry->kind = JRN_UPDATE;
    copy_id(entry->scan_id, scan_id);
    entry->prev_risk = prev_risk;
    entry->prev_status = prev_status;
    jrn->depth += 1;
}

void jrn_record_remove(Journal *jrn, const Entity *entity)
{
    if (jrn->depth >= JRN_CAP) {
        return;
    }
    JournalEntry *entry = &jrn->entries[jrn->depth];
    memset(entry, 0, sizeof *entry);
    entry->kind = JRN_REMOVE;
    dom_clone(&entry->snapshot, entity);
    copy_id(entry->scan_id, entity->id);
    jrn->depth += 1;
}

int64_t jrn_depth(const Journal *jrn)
{
    return (int64_t)jrn->depth;
}

void jrn_rollback(Journal *jrn, Registry *reg, int64_t count,
                  int64_t *restored)
{
    *restored = 0;
    for (int64_t step = 0; step < count; step += 1) {
        JournalEntry *entry = &jrn->entries[jrn->depth - 1];
        jrn->depth -= 1;
        if (entry->kind == JRN_REGISTER) {
            Entity discarded;
            reg_remove(reg, entry->scan_id, &discarded);
        } else if (entry->kind == JRN_UPDATE) {
            int index = reg_index(reg, entry->scan_id);
            if (index >= 0) {
                Entity restored_entity = reg->items[index];
                restored_entity.risk = entry->prev_risk;
                restored_entity.status = entry->prev_status;
                reg_replace(reg, index, &restored_entity);
            }
        } else {
            reg_add(reg, &entry->snapshot);
        }
        *restored += 1;
    }
}
