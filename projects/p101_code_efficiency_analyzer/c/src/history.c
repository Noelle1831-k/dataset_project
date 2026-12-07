#include "app.h"

void history_init(History *history)
{
    history->depth = 0;
}

bool history_push(History *history, const Entry *entry)
{
    if (history->depth >= MAX_HISTORY) {
        return false;
    }
    history->entries[history->depth] = *entry;
    history->depth += 1;
    return true;
}

bool history_pop(History *history, Entry *out)
{
    if (history->depth <= 0) {
        return false;
    }
    history->depth -= 1;
    *out = history->entries[history->depth];
    return true;
}

Entry make_add_entry(const char *rid)
{
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_ADD;
    strcpy(entry.rid, rid);
    entry.has_record = false;
    return entry;
}

Entry make_update_entry(const char *rid, const char *field, int64_t old_value)
{
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_UPDATE;
    strcpy(entry.rid, rid);
    strcpy(entry.field, field);
    entry.old_value = old_value;
    entry.has_record = false;
    return entry;
}

Entry make_delete_entry(const Record *record)
{
    Entry entry;
    memset(&entry, 0, sizeof(entry));
    entry.kind = KIND_DEL;
    strcpy(entry.rid, record->rid);
    entry.record = *record;
    entry.has_record = true;
    return entry;
}
