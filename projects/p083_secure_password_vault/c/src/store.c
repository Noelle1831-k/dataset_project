#include "app.h"

void store_init(Store *store) {
    memset(store, 0, sizeof(Store));
    store->next_id = 1;
    store->gen_seq = 0;
}

Vault *store_find_vault(Store *store, const char *name) {
    int index;
    for (index = 0; index < MAX_VAULTS; index += 1) {
        Vault *vault = &store->vaults[index];
        if (vault->used && strcmp(vault->name, name) == 0) {
            return vault;
        }
    }
    return NULL;
}

Vault *store_create_vault(Store *store, const char *name) {
    int index;
    for (index = 0; index < MAX_VAULTS; index += 1) {
        Vault *vault = &store->vaults[index];
        if (!vault->used) {
            memset(vault, 0, sizeof(Vault));
            strcpy(vault->name, name);
            vault->used = 1;
            vault->count = 0;
            return vault;
        }
    }
    return NULL;
}

Entry *store_find_entry(Store *store, int eid) {
    int index;
    for (index = 0; index < MAX_ENTRIES; index += 1) {
        Entry *entry = &store->entries[index];
        if (entry->used && entry->eid == eid) {
            return entry;
        }
    }
    return NULL;
}

int store_total_entries(Store *store) {
    int index;
    int total = 0;
    for (index = 0; index < MAX_ENTRIES; index += 1) {
        if (store->entries[index].used) {
            total += 1;
        }
    }
    return total;
}

int store_has_site(Store *store, Vault *vault, const char *site) {
    int index;
    for (index = 0; index < vault->count; index += 1) {
        Entry *entry = store_find_entry(store, vault->entry_ids[index]);
        if (entry != NULL && strcmp(entry->site, site) == 0) {
            return 1;
        }
    }
    return 0;
}

int store_room_in_vault(Vault *vault) {
    return vault->count < MAX_PER_VAULT;
}

Entry *store_insert_entry(Store *store, Vault *vault, const char *site,
                          const char *password, int score, char grade) {
    int index;
    Entry *slot = NULL;
    for (index = 0; index < MAX_ENTRIES; index += 1) {
        if (!store->entries[index].used) {
            slot = &store->entries[index];
            break;
        }
    }
    if (slot == NULL) {
        return NULL;
    }
    memset(slot, 0, sizeof(Entry));
    slot->used = 1;
    slot->eid = store->next_id;
    store->next_id = store->next_id + 1;
    strcpy(slot->vault, vault->name);
    strcpy(slot->site, site);
    strcpy(slot->password, password);
    slot->score = score;
    slot->grade = grade;
    vault->entry_ids[vault->count] = slot->eid;
    vault->count += 1;
    return slot;
}

int store_drop_entry(Store *store, int eid, Entry *out) {
    int index;
    Vault *vault;
    for (index = 0; index < MAX_ENTRIES; index += 1) {
        Entry *entry = &store->entries[index];
        if (entry->used && entry->eid == eid) {
            *out = *entry;
            entry->used = 0;
            vault = store_find_vault(store, entry->vault);
            if (vault != NULL) {
                int position;
                for (position = 0; position < vault->count; position += 1) {
                    if (vault->entry_ids[position] == eid) {
                        int move;
                        for (move = position; move < vault->count - 1; move += 1) {
                            vault->entry_ids[move] = vault->entry_ids[move + 1];
                        }
                        vault->count -= 1;
                        break;
                    }
                }
            }
            return 1;
        }
    }
    return 0;
}

int store_restore_entry(Store *store, const Entry *snapshot) {
    int index;
    Vault *vault;
    Entry *slot = NULL;
    vault = store_find_vault(store, snapshot->vault);
    if (vault == NULL) {
        return 0;
    }
    for (index = 0; index < MAX_ENTRIES; index += 1) {
        if (!store->entries[index].used) {
            slot = &store->entries[index];
            break;
        }
    }
    if (slot == NULL) {
        return 0;
    }
    *slot = *snapshot;
    slot->used = 1;
    vault->entry_ids[vault->count] = slot->eid;
    vault->count += 1;
    if (slot->eid >= store->next_id) {
        store->next_id = slot->eid + 1;
    }
    return 1;
}

int store_vault_entries(Store *store, const char *name, Entry **items, int limit) {
    Vault *vault = store_find_vault(store, name);
    int index;
    int count = 0;
    if (vault == NULL) {
        return 0;
    }
    for (index = 0; index < vault->count && count < limit; index += 1) {
        Entry *entry = store_find_entry(store, vault->entry_ids[index]);
        if (entry != NULL) {
            items[count] = entry;
            count += 1;
        }
    }
    return count;
}

int store_all_entries(Store *store, Entry **items, int limit) {
    int index;
    int count = 0;
    for (index = 0; index < MAX_ENTRIES && count < limit; index += 1) {
        if (store->entries[index].used) {
            items[count] = &store->entries[index];
            count += 1;
        }
    }
    return count;
}
