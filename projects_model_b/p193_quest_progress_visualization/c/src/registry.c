#include "common.h"

static unsigned int reg_hash(const char *id)
{
    unsigned int hash = 2166136261u;
    for (const unsigned char *cursor = (const unsigned char *)id; *cursor != '\0'; cursor++) {
        hash ^= *cursor;
        hash *= 16777619u;
    }
    return hash;
}

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

int reg_size(const Registry *registry)
{
    return registry->size;
}

Quest *reg_find(Registry *registry, const char *id)
{
    if (registry->size == 0) {
        return NULL;
    }
    unsigned int position = reg_hash(id) % REG_SLOTS;
    for (int probe = 0; probe < REG_SLOTS; probe++) {
        int slot = registry->slots[position];
        if (slot == 0) {
            return NULL;
        }
        Quest *quest = &registry->items[slot - 1];
        if (strcmp(quest->id, id) == 0) {
            return quest;
        }
        position = (position + 1u) % REG_SLOTS;
    }
    return NULL;
}

StatusCode reg_add(Registry *registry, const Quest *quest)
{
    if (reg_find(registry, quest->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (registry->size >= QUEST_MAX) {
        return ST_FULL;
    }
    int index = registry->size;
    registry->items[index] = *quest;
    registry->size++;
    unsigned int position = reg_hash(quest->id) % REG_SLOTS;
    while (registry->slots[position] != 0) {
        position = (position + 1u) % REG_SLOTS;
    }
    registry->slots[position] = index + 1;
    return ST_OK;
}

int64_t reg_status_count(const Registry *registry, int status)
{
    int64_t total = 0;
    for (int i = 0; i < registry->size; i++) {
        if (registry->items[i].status == status) {
            total++;
        }
    }
    return total;
}

int64_t reg_reward_total(const Registry *registry)
{
    int64_t total = 0;
    for (int i = 0; i < registry->size; i++) {
        total += registry->items[i].reward;
    }
    return total;
}
