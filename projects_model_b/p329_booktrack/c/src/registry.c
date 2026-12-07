#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

Profile *reg_find_profile(Registry *registry, const char *user)
{
    int i;
    for (i = 0; i < MAX_PROFILES; ++i) {
        if (registry->profiles[i].used &&
            strcmp(registry->profiles[i].user, user) == 0) {
            return &registry->profiles[i];
        }
    }
    return NULL;
}

Entry *reg_find_entry(Registry *registry, const char *user, const char *book)
{
    int i;
    for (i = 0; i < MAX_ENTRIES; ++i) {
        Entry *entry = &registry->entries[i];
        if (entry->used && strcmp(entry->user, user) == 0 &&
            strcmp(entry->book, book) == 0) {
            return entry;
        }
    }
    return NULL;
}

StatusCode reg_put_profile(Registry *registry, const Profile *profile)
{
    Profile *slot = reg_find_profile(registry, profile->user);
    if (slot != NULL) {
        *slot = *profile;
        return ST_OK;
    }
    if (registry->nprofiles >= MAX_PROFILES) {
        return ST_RANGE;
    }
    for (int i = 0; i < MAX_PROFILES; ++i) {
        if (!registry->profiles[i].used) {
            registry->profiles[i] = *profile;
            registry->nprofiles += 1;
            return ST_OK;
        }
    }
    return ST_RANGE;
}

StatusCode reg_put_entry(Registry *registry, const Entry *entry)
{
    Entry *slot = reg_find_entry(registry, entry->user, entry->book);
    if (slot != NULL) {
        *slot = *entry;
        return ST_OK;
    }
    if (registry->nentries >= MAX_ENTRIES) {
        return ST_RANGE;
    }
    for (int i = 0; i < MAX_ENTRIES; ++i) {
        if (!registry->entries[i].used) {
            registry->entries[i] = *entry;
            registry->nentries += 1;
            return ST_OK;
        }
    }
    return ST_RANGE;
}

bool reg_remove_profile(Registry *registry, const char *user)
{
    Profile *profile = reg_find_profile(registry, user);
    if (profile == NULL) {
        return false;
    }
    memset(profile, 0, sizeof(*profile));
    registry->nprofiles -= 1;
    return true;
}

bool reg_remove_entry(Registry *registry, const char *user, const char *book)
{
    Entry *entry = reg_find_entry(registry, user, book);
    if (entry == NULL) {
        return false;
    }
    memset(entry, 0, sizeof(*entry));
    registry->nentries -= 1;
    return true;
}
