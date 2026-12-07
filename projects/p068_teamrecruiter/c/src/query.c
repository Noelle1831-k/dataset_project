#include "app.h"

bool matches_query(const Player *player, const char *role,
                   long long minimum_skill, long long maximum_cost) {
    if (player->signed_flag) {
        return false;
    }
    if (strcmp(role, "*") != 0 && strcmp(player->role, role) != 0) {
        return false;
    }
    if (player->skill < minimum_skill) {
        return false;
    }
    if (player->cost > maximum_cost) {
        return false;
    }
    return true;
}

static int compare_ids(const void *left, const void *right) {
    const Player *a = *(const Player *const *)left;
    const Player *b = *(const Player *const *)right;
    return strcmp(a->id, b->id);
}

void handle_query(State *state, int argc, char **argv) {
    Player *matches[MAX_POOL];
    long long minimum_skill = 0;
    long long maximum_cost = 0;
    int count = 0;
    int index;
    if (!state->initialized) {
        print_error("NO_INIT");
        return;
    }
    if (!has_arity(argc, 4)) {
        print_error("BAD_ARGS");
        return;
    }
    if (!token_ok(argv[1])) {
        print_error("BAD_ARGS");
        return;
    }
    if (!parse_nonneg(argv[2], &minimum_skill) ||
        !parse_nonneg(argv[3], &maximum_cost)) {
        print_error("BAD_NUM");
        return;
    }
    for (index = 0; index < state->player_count; index += 1) {
        if (matches_query(&state->players[index], argv[1],
                          minimum_skill, maximum_cost)) {
            matches[count] = &state->players[index];
            count += 1;
        }
    }
    qsort(matches, (size_t)count, sizeof(Player *), compare_ids);
    printf("COUNT %d\n", count);
    for (index = 0; index < count; index += 1) {
        printf("PLAYER %s %lld %lld %lld\n", matches[index]->id,
               matches[index]->skill, matches[index]->potential,
               matches[index]->cost);
    }
}
