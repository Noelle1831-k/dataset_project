#include "common.h"

StatusCode reg_init(Registry *registry) {
    registry->cap = 8;
    registry->len = 0;
    registry->items = (Card *)malloc(registry->cap * sizeof(Card));
    return registry->items == NULL ? ST_STATE : ST_OK;
}

void reg_free(Registry *registry) {
    free(registry->items);
    registry->items = NULL;
    registry->len = 0;
    registry->cap = 0;
}

static size_t lower_bound(const Registry *registry, const char *id, bool *found) {
    size_t low = 0;
    size_t high = registry->len;
    *found = false;
    while (low < high) {
        size_t mid = low + (high - low) / 2;
        int comparison = strcmp(registry->items[mid].id, id);
        if (comparison < 0) {
            low = mid + 1;
        } else if (comparison > 0) {
            high = mid;
        } else {
            *found = true;
            return mid;
        }
    }
    return low;
}

StatusCode reg_add(Registry *registry, const Card *card) {
    bool found = false;
    size_t at = lower_bound(registry, card->id, &found);
    if (found) {
        return ST_DUP;
    }
    if (registry->len == registry->cap) {
        size_t next = registry->cap * 2;
        Card *grown = (Card *)realloc(registry->items, next * sizeof(Card));
        if (grown == NULL) {
            return ST_STATE;
        }
        registry->items = grown;
        registry->cap = next;
    }
    if (at < registry->len) {
        memmove(&registry->items[at + 1], &registry->items[at],
                (registry->len - at) * sizeof(Card));
    }
    registry->items[at] = *card;
    registry->len++;
    return ST_OK;
}

StatusCode reg_find(const Registry *registry, const char *id, const Card **out) {
    bool found = false;
    size_t at = lower_bound(registry, id, &found);
    if (!found) {
        return ST_NOT_FOUND;
    }
    *out = &registry->items[at];
    return ST_OK;
}

StatusCode reg_replace(Registry *registry, const Card *card) {
    bool found = false;
    size_t at = lower_bound(registry, card->id, &found);
    if (!found) {
        return ST_NOT_FOUND;
    }
    registry->items[at] = *card;
    return ST_OK;
}

StatusCode reg_remove(Registry *registry, const char *id, Card *out) {
    bool found = false;
    size_t at = lower_bound(registry, id, &found);
    if (!found) {
        return ST_NOT_FOUND;
    }
    *out = registry->items[at];
    if (at + 1 < registry->len) {
        memmove(&registry->items[at], &registry->items[at + 1],
                (registry->len - at - 1) * sizeof(Card));
    }
    registry->len--;
    return ST_OK;
}

const Card *reg_items(const Registry *registry, size_t *count) {
    *count = registry->len;
    return registry->items;
}

Totals reg_totals(const Registry *registry) {
    Totals totals = {0, 0, 0, 0};
    totals.cards = (int64_t)registry->len;
    for (size_t index = 0; index < registry->len; index++) {
        const Card *card = &registry->items[index];
        totals.units += card->qty;
        totals.value += card->qty * card->value;
        totals.score += dom_score(card);
    }
    return totals;
}

void reg_counts(const Registry *registry, ConditionCounts *counts) {
    memset(counts, 0, sizeof(*counts));
    for (size_t index = 0; index < registry->len; index++) {
        int bucket = dom_condition_index(registry->items[index].condition);
        if (bucket >= 0) {
            counts->counts[bucket]++;
        }
    }
}
