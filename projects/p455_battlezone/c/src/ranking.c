#include "app.h"

int parse_choice(const char *token, const char *const *choices, int count,
                 char *value) {
    char candidate[8];
    copy_upper(token, candidate, sizeof(candidate));
    for (int i = 0; i < count; i += 1) {
        if (strcmp(candidate, choices[i]) == 0) {
            snprintf(value, 8, "%s", candidate);
            return 1;
        }
    }
    return 0;
}

int compare_tanks(const void *left_ptr, const void *right_ptr) {
    Tank *left = *(Tank *const *)left_ptr;
    Tank *right = *(Tank *const *)right_ptr;
    if (left->kills != right->kills) {
        return left->kills > right->kills ? -1 : 1;
    }
    if (left->damage != right->damage) {
        return left->damage > right->damage ? -1 : 1;
    }
    if (left->hp != right->hp) {
        return left->hp > right->hp ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

Result rank_tanks(World *state, const ParsedCommand *command) {
    static const char *team_choices[] = {"ALL", "A", "B"};
    static const char *type_choices[] = {"ALL", "LT", "MT", "HT"};
    char team[8] = "ALL";
    char type[8] = "ALL";
    int limit = 0;
    if (command->argc < 1 || command->argc > 3) {
        return result_error("SYNTAX");
    }
    if (!ensure_ready(state)) {
        return result_error("INIT");
    }
    if (!parse_bounded(command->args[0], 0, 200, &limit)) {
        return result_error("ARG");
    }
    if (command->argc >= 2 &&
        !parse_choice(command->args[1], team_choices, 3, team)) {
        return result_error("TEAM");
    }
    if (command->argc == 3 &&
        !parse_choice(command->args[2], type_choices, 4, type)) {
        return result_error("TYPE");
    }
    Tank *chosen[MAX_TANKS];
    int count = select_tanks(state, team, type, chosen);
    qsort(chosen, (size_t)count, sizeof(Tank *), compare_tanks);
    int shown = limit < count ? limit : count;
    Result result;
    result.ok = 1;
    result.code[0] = '\0';
    size_t used = 0;
    for (int i = 0; i < shown; i += 1) {
        Tank *tank = chosen[i];
        int wrote = snprintf(result.text + used, OUTPUT_MAX - used,
                             "RANK %d %s %s %s %d %d %d\n", i + 1,
                             tank->id, tank->team, tank->type, tank->kills,
                             tank->damage, tank->hp);
        if (wrote > 0) {
            used += (size_t)wrote;
        }
    }
    snprintf(result.text + used, OUTPUT_MAX - used, "END RANK %d", shown);
    return result;
}
