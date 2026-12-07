#include "common.h"

int srch_compare_difficulty(const void *left, const void *right) {
    const Quest *a = (const Quest *)left;
    const Quest *b = (const Quest *)right;
    const int64_t score_a = dom_score(a);
    const int64_t score_b = dom_score(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->qid, b->qid);
}

void srch_by_difficulty(Quest *quests, size_t count) {
    if (count > 1) {
        qsort(quests, count, sizeof(Quest), srch_compare_difficulty);
    }
}

size_t srch_leaderboard(const Registry *registry, int64_t limit, Quest *out) {
    Quest ranked[QUEST_REGISTRY_MAX];
    const size_t total = reg_copy_all(registry, ranked);
    size_t take;
    srch_by_difficulty(ranked, total);
    take = (size_t)limit;
    if (take > total) {
        take = total;
    }
    if (take > 0) {
        memcpy(out, ranked, take * sizeof(Quest));
    }
    return take;
}

size_t srch_tier_roster(const Registry *registry, const char *tier, Quest *out) {
    static const char *labels[5] = {
        "EASY", "MODERATE", "HARD", "SEVERE", "LEGENDARY"
    };
    Quest selected[QUEST_REGISTRY_MAX];
    size_t total = 0;
    size_t index;
    int slot;
    for (slot = 0; slot < 5; ++slot) {
        if (strcmp(labels[slot], tier) == 0) {
            break;
        }
    }
    if (slot == 5) {
        return 0;
    }
    for (index = 0; index < registry->count; ++index) {
        if (strcmp(dom_tier(&registry->items[index]), tier) == 0) {
            selected[total] = registry->items[index];
            total += 1;
        }
    }
    srch_by_difficulty(selected, total);
    if (total > 0) {
        memcpy(out, selected, total * sizeof(Quest));
    }
    return total;
}
