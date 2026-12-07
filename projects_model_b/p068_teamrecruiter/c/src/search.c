#include "common.h"

typedef struct {
    bool textual;
    int64_t number;
    const char *text;
} SortValue;

static const char *g_sort_key = "score";
static const char *g_sort_order = "desc";

static SortValue srch_value(const Player *player, const char *key) {
    SortValue value = {false, 0, ""};
    if (strcmp(key, "name") == 0) {
        value.textual = true;
        value.text = player->name;
    } else if (strcmp(key, "score") == 0) {
        value.number = player->score;
    } else if (strcmp(key, "skill") == 0) {
        value.number = player->skill;
    } else if (strcmp(key, "age") == 0) {
        value.number = player->age;
    } else {
        value.number = player->fee;
    }
    return value;
}

static int srch_compare(const void *left_ptr, const void *right_ptr) {
    const Player *left = (const Player *)left_ptr;
    const Player *right = (const Player *)right_ptr;
    SortValue a = srch_value(left, g_sort_key);
    SortValue b = srch_value(right, g_sort_key);
    if (a.textual != b.textual) {
        return a.textual ? -1 : 1;
    }
    if (a.textual && strcmp(a.text, b.text) != 0) {
        int comparison = strcmp(a.text, b.text);
        if (strcmp(g_sort_order, "asc") == 0) {
            return comparison < 0 ? -1 : 1;
        }
        return comparison > 0 ? -1 : 1;
    }
    if (!a.textual && a.number != b.number) {
        if (strcmp(g_sort_order, "asc") == 0) {
            return a.number < b.number ? -1 : 1;
        }
        return a.number > b.number ? -1 : 1;
    }
    int tie = strcmp(left->id, right->id);
    if (tie == 0) {
        return 0;
    }
    return tie < 0 ? -1 : 1;
}

int srch_shortlist(const Registry *registry, const char *role, int64_t min_skill,
                   const char *key, const char *order, int64_t limit,
                   Player *out, int cap) {
    int count = 0;
    for (int i = 0; i < registry->count && count < cap; i++) {
        const Player *player = &registry->items[i];
        if (strcmp(role, TR_ROLE_ANY) != 0 && strcmp(player->role, role) != 0) {
            continue;
        }
        if (player->skill < min_skill) {
            continue;
        }
        out[count] = *player;
        count++;
    }
    g_sort_key = key;
    g_sort_order = order;
    qsort(out, (size_t)count, sizeof(Player), srch_compare);
    if (limit > 0 && count > (int)limit) {
        count = (int)limit;
    }
    return count;
}
