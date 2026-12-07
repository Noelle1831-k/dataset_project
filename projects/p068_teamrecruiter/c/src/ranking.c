#include "app.h"

long long score_of(const Player *player) {
    return player->skill * 3 + player->potential * 2 - player->cost;
}

static int compare_rank(const void *left, const void *right) {
    const Player *a = *(const Player *const *)left;
    const Player *b = *(const Player *const *)right;
    long long left_value = score_of(a);
    long long right_value = score_of(b);
    if (left_value != right_value) {
        return left_value > right_value ? -1 : 1;
    }
    if (a->skill != b->skill) {
        return a->skill > b->skill ? -1 : 1;
    }
    if (a->potential != b->potential) {
        return a->potential > b->potential ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void handle_rank(State *state, int argc, char **argv) {
    Player *ranked[MAX_POOL];
    long long limit = 0;
    int count = 0;
    int wanted;
    int index;
    if (!state->initialized) {
        print_error("NO_INIT");
        return;
    }
    if (!has_arity(argc, 2)) {
        print_error("BAD_ARGS");
        return;
    }
    if (!parse_positive(argv[1], &limit)) {
        print_error("BAD_NUM");
        return;
    }
    for (index = 0; index < state->player_count; index += 1) {
        if (!state->players[index].signed_flag) {
            ranked[count] = &state->players[index];
            count += 1;
        }
    }
    qsort(ranked, (size_t)count, sizeof(Player *), compare_rank);
    wanted = count;
    if (limit < (long long)count) {
        wanted = (int)limit;
    }
    printf("RANK %d\n", wanted);
    for (index = 0; index < wanted; index += 1) {
        printf("RANK %d %s %lld\n", index + 1, ranked[index]->id,
               score_of(ranked[index]));
    }
}
