#include "common.h"

void reg_init(Registry *registry) {
    registry->count = 0;
}

Story *reg_find(Registry *registry, const char *story_id) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].story_id, story_id) == 0) {
            return &registry->items[i];
        }
    }
    return NULL;
}

bool reg_add(Registry *registry, const Story *story) {
    Story *existing = reg_find(registry, story->story_id);
    if (existing != NULL) {
        *existing = *story;
        return true;
    }
    if (registry->count >= MAX_STORIES) return false;
    registry->items[registry->count] = *story;
    registry->count++;
    return true;
}

bool reg_remove(Registry *registry, const char *story_id, Story *removed) {
    for (int i = 0; i < registry->count; i++) {
        if (strcmp(registry->items[i].story_id, story_id) == 0) {
            *removed = registry->items[i];
            for (int j = i; j + 1 < registry->count; j++) {
                registry->items[j] = registry->items[j + 1];
            }
            registry->count--;
            return true;
        }
    }
    return false;
}

void reg_restore(Registry *registry, const Story *story) {
    reg_add(registry, story);
}

int reg_count(const Registry *registry) {
    return registry->count;
}
