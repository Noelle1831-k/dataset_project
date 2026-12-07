#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

int reg_find(const Registry *registry, const char *id)
{
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode reg_add(Registry *registry, const Article *article)
{
    if (reg_find(registry, article->id) >= 0) {
        return ST_DUPLICATE;
    }
    if (registry->count >= SN_MAX_ARTICLES) {
        return ST_BAD_ARG;
    }
    registry->items[registry->count] = *article;
    registry->count++;
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Article *article)
{
    int index = reg_find(registry, article->id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    registry->items[index] = *article;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id)
{
    int index = reg_find(registry, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    for (int slot = index; slot + 1 < registry->count; slot++) {
        registry->items[slot] = registry->items[slot + 1];
    }
    registry->count--;
    return ST_OK;
}

void reg_set_pref(Registry *registry, const Pref *pref)
{
    for (int index = 0; index < registry->pref_count; index++) {
        Pref *current = &registry->prefs[index];
        if (current->used && strcmp(current->user, pref->user) == 0 &&
            strcmp(current->topic, pref->topic) == 0) {
            *current = *pref;
            return;
        }
    }
    if (registry->pref_count < SN_MAX_PREFS) {
        registry->prefs[registry->pref_count] = *pref;
        registry->pref_count++;
    }
}

int reg_pref_weight(const Registry *registry, const char *user, const char *topic)
{
    for (int index = 0; index < registry->pref_count; index++) {
        const Pref *pref = &registry->prefs[index];
        if (pref->used && strcmp(pref->user, user) == 0 &&
            strcmp(pref->topic, topic) == 0) {
            return pref->weight;
        }
    }
    return 0;
}

bool reg_has_user(const Registry *registry, const char *user)
{
    for (int index = 0; index < registry->pref_count; index++) {
        if (registry->prefs[index].used &&
            strcmp(registry->prefs[index].user, user) == 0) {
            return true;
        }
    }
    return false;
}
