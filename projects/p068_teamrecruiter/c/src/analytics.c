#include "app.h"

void handle_stats(State *state, int argc, char **argv) {
    char roles[MAX_POOL][MAX_TOKEN_LEN];
    long long values[MAX_POOL];
    char top_role[MAX_TOKEN_LEN];
    long long total_skill = 0;
    long long total_potential = 0;
    long long signed_cost = 0;
    long long best_value = 0;
    long long average_skill = 0;
    long long average_potential = 0;
    int role_count = 0;
    int signed_count = 0;
    int available = 0;
    int found_role;
    int index;
    int role_index;
    bool has_best = false;
    (void)argv;
    if (!state->initialized) {
        print_error("NO_INIT");
        return;
    }
    if (!has_arity(argc, 1)) {
        print_error("BAD_ARGS");
        return;
    }
    for (index = 0; index < state->player_count; index += 1) {
        Player *player = &state->players[index];
        total_skill += player->skill;
        total_potential += player->potential;
        if (player->signed_flag) {
            signed_count += 1;
            signed_cost += player->cost;
        } else {
            available += 1;
            found_role = -1;
            for (role_index = 0; role_index < role_count; role_index += 1) {
                if (strcmp(roles[role_index], player->role) == 0) {
                    found_role = role_index;
                    break;
                }
            }
            if (found_role < 0) {
                copy_token(roles[role_count], player->role);
                values[role_count] = score_of(player);
                role_count += 1;
            } else {
                values[found_role] += score_of(player);
            }
        }
    }
    if (state->player_count > 0) {
        average_skill = total_skill / state->player_count;
        average_potential = total_potential / state->player_count;
    }
    copy_token(top_role, "-");
    for (role_index = 0; role_index < role_count; role_index += 1) {
        if (!has_best || values[role_index] > best_value) {
            has_best = true;
            best_value = values[role_index];
            copy_token(top_role, roles[role_index]);
        } else if (values[role_index] == best_value &&
                   strcmp(roles[role_index], top_role) < 0) {
            copy_token(top_role, roles[role_index]);
        }
    }
    printf("STATS %d %d %lld %lld %lld %lld %s\n", available, signed_count,
           state->budget, average_skill, average_potential, signed_cost,
           top_role);
}
