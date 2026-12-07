#include "common.h"

static int reg_index(const Registry *registry, const char *qid) {
    size_t index;
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(registry->items[index].qid, qid) == 0) {
            return (int)index;
        }
    }
    return -1;
}

void reg_init(Registry *registry) {
    registry->count = 0;
}

size_t reg_count(const Registry *registry) {
    return registry->count;
}

Quest *reg_find(Registry *registry, const char *qid) {
    const int index = reg_index(registry, qid);
    return index < 0 ? NULL : &registry->items[index];
}

const Quest *reg_find_const(const Registry *registry, const char *qid) {
    const int index = reg_index(registry, qid);
    return index < 0 ? NULL : &registry->items[index];
}

bool reg_put(Registry *registry, const Quest *quest) {
    Quest *slot = reg_find(registry, quest->qid);
    if (slot != NULL) {
        *slot = *quest;
        return true;
    }
    if (registry->count >= QUEST_REGISTRY_MAX) {
        return false;
    }
    registry->items[registry->count] = *quest;
    registry->count += 1;
    return true;
}

bool reg_remove(Registry *registry, const char *qid) {
    const int index = reg_index(registry, qid);
    size_t pos;
    if (index < 0) {
        return false;
    }
    pos = (size_t)index;
    while (pos + 1 < registry->count) {
        registry->items[pos] = registry->items[pos + 1];
        pos += 1;
    }
    registry->count -= 1;
    return true;
}

size_t reg_copy_all(const Registry *registry, Quest *out) {
    if (registry->count > 0) {
        memcpy(out, registry->items, registry->count * sizeof(Quest));
    }
    return registry->count;
}

void reg_tier_counts(const Registry *registry, int64_t out[5]) {
    static const char *labels[5] = {
        "EASY", "MODERATE", "HARD", "SEVERE", "LEGENDARY"
    };
    size_t index;
    memset(out, 0, 5 * sizeof(int64_t));
    for (index = 0; index < registry->count; ++index) {
        const char *tier = dom_tier(&registry->items[index]);
        int slot;
        for (slot = 0; slot < 5; ++slot) {
            if (strcmp(labels[slot], tier) == 0) {
                out[slot] += 1;
                break;
            }
        }
    }
}
