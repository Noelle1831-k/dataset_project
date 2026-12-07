#include "app.h"

static void route_query(State *state, char tokens[][MAX_TOKEN], int count) {
    if (count < 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    const char *mode = tokens[1];
    if (strcmp(mode, "ALL") == 0 || strcmp(mode, "OPEN") == 0 ||
        strcmp(mode, "DONE") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        print_query_list(state, mode, "");
        return;
    }
    if (strcmp(mode, "CAT") == 0) {
        if (count != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        if (!valid_text(tokens[2], MAX_CATEGORY)) {
            printf("ERR ARG\n");
            return;
        }
        print_query_list(state, "CAT", tokens[2]);
        return;
    }
    if (strcmp(mode, "ID") == 0) {
        if (count != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        int quest_id = 0;
        if (!parse_int_token(tokens[2], 1, MAX_ID, &quest_id)) {
            printf("ERR ARG\n");
            return;
        }
        if (!print_detail(state, quest_id)) {
            printf("ERR NO_QUEST\n");
        }
        return;
    }
    printf("ERR MODE\n");
}

static void run_command(State *state, char tokens[][MAX_TOKEN], int count) {
    if (strcmp(tokens[0], "INIT") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        state_reset(state);
        printf("OK INIT\n");
        return;
    }
    if (strcmp(tokens[0], "QUEST") == 0) {
        if (count != 6) {
            printf("ERR SYNTAX\n");
            return;
        }
        int quest_id = 0;
        int difficulty = 0;
        int reward = 0;
        if (!parse_int_token(tokens[1], 1, MAX_ID, &quest_id) ||
            !parse_int_token(tokens[4], 1, 5, &difficulty) ||
            !parse_int_token(tokens[5], 0, 10000, &reward)) {
            printf("ERR ARG\n");
            return;
        }
        if (!valid_text(tokens[2], MAX_TITLE) || !valid_text(tokens[3], MAX_CATEGORY)) {
            printf("ERR ARG\n");
            return;
        }
        const char *code = create_quest(state, quest_id, tokens[2], tokens[3],
                                         difficulty, reward);
        if (code != NULL) {
            printf("ERR %s\n", code);
            return;
        }
        printf("OK QUEST %d\n", quest_id);
        return;
    }
    if (strcmp(tokens[0], "OBJ") == 0) {
        if (count != 4) {
            printf("ERR SYNTAX\n");
            return;
        }
        int quest_id = 0;
        int weight = 0;
        if (!parse_int_token(tokens[1], 1, MAX_ID, &quest_id) ||
            !parse_int_token(tokens[2], 1, 100, &weight)) {
            printf("ERR ARG\n");
            return;
        }
        if (!valid_text(tokens[3], MAX_DESC)) {
            printf("ERR ARG\n");
            return;
        }
        const char *code = attach_objective(state, quest_id, weight, tokens[3]);
        if (code != NULL) {
            printf("ERR %s\n", code);
            return;
        }
        Quest *quest = find_quest(state, quest_id);
        printf("OK OBJ %d %d\n", quest_id, quest->objective_count);
        return;
    }
    if (strcmp(tokens[0], "DO") == 0) {
        if (count != 3) {
            printf("ERR SYNTAX\n");
            return;
        }
        int quest_id = 0;
        int index = 0;
        if (!parse_int_token(tokens[1], 1, MAX_ID, &quest_id) ||
            !parse_int_token(tokens[2], 1, 1000, &index)) {
            printf("ERR ARG\n");
            return;
        }
        const char *code = complete_objective(state, quest_id, index);
        if (code != NULL) {
            printf("ERR %s\n", code);
            return;
        }
        int progress = 0;
        const char *status = "OPEN";
        mutation_result(state, quest_id, &progress, &status);
        printf("OK DO %d %d %d %s\n", quest_id, index, progress, status);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        Action entry;
        if (!undo_action(state, &entry)) {
            printf("ERR EMPTY\n");
            return;
        }
        printf("OK UNDO %s %d\n", entry.kind, entry.id);
        return;
    }
    if (strcmp(tokens[0], "QUERY") == 0) {
        route_query(state, tokens, count);
        return;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        if (count != 2) {
            printf("ERR SYNTAX\n");
            return;
        }
        int limit = 0;
        if (!parse_int_token(tokens[1], 1, 500, &limit)) {
            printf("ERR ARG\n");
            return;
        }
        print_rank(state, limit);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        if (count != 1) {
            printf("ERR SYNTAX\n");
            return;
        }
        print_stats(state);
        return;
    }
    printf("ERR SYNTAX\n");
}

int main(void) {
    State state;
    state_init(&state);
    char line[512];
    char tokens[MAX_TOKENS][MAX_TOKEN];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = tokenize_line(line, tokens);
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            if (count == 1) {
                break;
            }
            printf("ERR SYNTAX\n");
            continue;
        }
        run_command(&state, tokens, count);
    }
    return 0;
}
