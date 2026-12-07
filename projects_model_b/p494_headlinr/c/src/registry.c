#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
    registry->next_seq = 1;
}

Article *reg_get(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) return &registry->items[index];
    }
    return NULL;
}

Article *reg_add(Registry *registry, const Article *article) {
    if (registry->count >= MAX_ARTICLES || reg_get(registry, article->id) != NULL) return NULL;
    Article *slot = &registry->items[registry->count++];
    *slot = *article;
    slot->seq = registry->next_seq++;
    return slot;
}

bool reg_remove(Registry *registry, const char *id) {
    for (int index = 0; index < registry->count; index++) {
        if (strcmp(registry->items[index].id, id) == 0) {
            if (index + 1 < registry->count) {
                memmove(&registry->items[index], &registry->items[index + 1],
                        (size_t)(registry->count - index - 1) * sizeof(Article));
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

bool reg_insert_raw(Registry *registry, const Article *article) {
    if (registry->count >= MAX_ARTICLES || reg_get(registry, article->id) != NULL) return false;
    registry->items[registry->count++] = *article;
    return true;
}

int prefs_find(Preferences *preferences, const char *topic) {
    for (int index = 0; index < preferences->count; index++) {
        if (strcmp(preferences->items[index].topic, topic) == 0) return index;
    }
    return -1;
}

int64_t prefs_get(Preferences *preferences, const char *topic) {
    int index = prefs_find(preferences, topic);
    return index < 0 ? 0 : preferences->items[index].weight;
}

void prefs_set(Preferences *preferences, const char *topic, int64_t weight) {
    int index = prefs_find(preferences, topic);
    if (index >= 0) {
        preferences->items[index].weight = weight;
        return;
    }
    if (preferences->count >= MAX_PREFS) return;
    strcpy(preferences->items[preferences->count].topic, topic);
    preferences->items[preferences->count].weight = weight;
    preferences->count++;
}

void prefs_remove(Preferences *preferences, const char *topic) {
    int index = prefs_find(preferences, topic);
    if (index < 0) return;
    if (index + 1 < preferences->count) {
        memmove(&preferences->items[index], &preferences->items[index + 1],
                (size_t)(preferences->count - index - 1) * sizeof(Preference));
    }
    preferences->count--;
}
