#include "common.h"

static int srch_compare(const Player *left, const Player *right,
                        const char *field, bool descending) {
    if (strcmp(field, "id") == 0) {
        int order = strcmp(left->id, right->id);
        if (order == 0) {
            return 0;
        }
        return descending ? -order : order;
    }
    int64_t difference = 0;
    if (strcmp(field, "rating") == 0) {
        difference = left->rating - right->rating;
    } else if (strcmp(field, "wage") == 0) {
        difference = left->wage - right->wage;
    } else {
        difference = left->form - right->form;
    }
    if (difference != 0) {
        if (descending) {
            return difference > 0 ? -1 : 1;
        }
        return difference < 0 ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_filter(const Registry *registry, const char *role,
                 int64_t min_rating, Player selected[], int *count) {
    *count = 0;
    for (int index = 0; index < registry->count; ++index) {
        const Player *player = &registry->players[index];
        if (role[0] != '\0' && strcmp(player->role, role) != 0) {
            continue;
        }
        if (player->rating < min_rating) {
            continue;
        }
        selected[*count] = *player;
        *count += 1;
    }
}

void srch_sort(Player players[], int count, const char *field, const char *order) {
    const bool descending = strcmp(order, "desc") == 0;
    for (int index = 1; index < count; ++index) {
        Player key = players[index];
        int position = index - 1;
        while (position >= 0 &&
               srch_compare(&players[position], &key, field, descending) > 0) {
            players[position + 1] = players[position];
            position -= 1;
        }
        players[position + 1] = key;
    }
}

static int srch_top_compare(const Player *left, const Player *right) {
    if (left->rating != right->rating) {
        return left->rating > right->rating ? -1 : 1;
    }
    if (left->form != right->form) {
        return left->form > right->form ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_top(const Player players[], int count, int64_t limit,
              Player selected[], int *selected_count) {
    Player ranked[TM_MAX_PLAYERS];
    memcpy(ranked, players, (size_t)count * sizeof(Player));
    for (int index = 1; index < count; ++index) {
        Player key = ranked[index];
        int position = index - 1;
        while (position >= 0 &&
               srch_top_compare(&ranked[position], &key) > 0) {
            ranked[position + 1] = ranked[position];
            position -= 1;
        }
        ranked[position + 1] = key;
    }
    *selected_count = 0;
    while (*selected_count < count && *selected_count < limit) {
        selected[*selected_count] = ranked[*selected_count];
        *selected_count += 1;
    }
}
