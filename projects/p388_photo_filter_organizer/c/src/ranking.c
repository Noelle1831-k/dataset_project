#include "app.h"

int strength_component(const Filter *item) {
    return item->strength * 2;
}

int tag_component(const Filter *item) {
    return item->tag_count * 7;
}

int preference_component(const Filter *item) {
    return item->favorite * 25;
}

int filter_score(const Filter *item) {
    return strength_component(item) + tag_component(item) +
           preference_component(item) + (int)strlen(item->name);
}

void rank_print(Store *store, int limit, const char *category) {
    const Filter *chosen[MAX_FILTERS];
    int count = 0;
    for (int idx = 0; idx < store->count; idx += 1) {
        if (strcmp(category, "*") == 0 ||
            strcmp(store->items[idx].category, category) == 0) {
            chosen[count] = &store->items[idx];
            count += 1;
        }
    }
    for (int left = 0; left < count; left += 1) {
        int best = left;
        int best_score = filter_score(chosen[left]);
        for (int right = left + 1; right < count; right += 1) {
            int score = filter_score(chosen[right]);
            if (score > best_score ||
                (score == best_score && chosen[right]->id < chosen[best]->id)) {
                best = right;
                best_score = score;
            }
        }
        if (best != left) {
            const Filter *swap = chosen[left];
            chosen[left] = chosen[best];
            chosen[best] = swap;
        }
    }
    int shown = limit < count ? limit : count;
    printf("RANKED %d\n", shown);
    for (int idx = 0; idx < shown; idx += 1) {
        printf("%d %d\n", chosen[idx]->id, filter_score(chosen[idx]));
    }
}
