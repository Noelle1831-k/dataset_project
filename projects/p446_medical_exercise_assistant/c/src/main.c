#include "app.h"

static void print_error(MutationResult result) {
    if (result == MUT_EXISTS) {
        printf("ERR EXISTS\n");
    } else if (result == MUT_NOT_FOUND) {
        printf("ERR NOT_FOUND\n");
    } else if (result == MUT_DUPLICATE) {
        printf("ERR DUPLICATE\n");
    } else if (result == MUT_FULL) {
        printf("ERR FULL\n");
    }
}

static void route(Store *store, char **tokens, int count) {
    Exercise exercise;
    MutationResult result = MUT_OK;
    int exercise_id = 0;
    int difficulty = 0;
    int reps = 0;
    int minutes = 0;
    int weekly = 0;
    int removed = 0;
    char action[ACTION_SIZE];
    if (strcmp(tokens[0], "ADD") == 0) {
        if (!parse_exercise(tokens, count, &exercise)) {
            printf("ERR INVALID\n");
            return;
        }
        result = mutation_add(store, &exercise);
        if (result == MUT_OK) {
            printf("OK ADD %d\n", exercise.id);
        } else {
            print_error(result);
        }
        return;
    }
    if (strcmp(tokens[0], "UPDATE") == 0) {
        if (count != 5 || !parse_integer(tokens[1], 1, 1000000, &exercise_id) ||
            !parse_integer(tokens[2], 1, 5, &difficulty) ||
            !parse_integer(tokens[3], 1, 500, &reps) ||
            !parse_integer(tokens[4], 1, 120, &minutes)) {
            printf("ERR INVALID\n");
            return;
        }
        result = mutation_update(store, exercise_id, difficulty, reps, minutes);
        if (result == MUT_OK) {
            printf("OK UPDATE %d\n", exercise_id);
        } else {
            print_error(result);
        }
        return;
    }
    if (strcmp(tokens[0], "DELETE") == 0) {
        if (count != 2 || !parse_integer(tokens[1], 1, 1000000, &exercise_id)) {
            printf("ERR INVALID\n");
            return;
        }
        result = mutation_delete(store, exercise_id, &removed);
        if (result == MUT_OK) {
            printf("OK DELETE %d %d\n", exercise_id, removed);
        } else {
            print_error(result);
        }
        return;
    }
    if (strcmp(tokens[0], "PRESCRIBE") == 0) {
        if (count != 4 || !valid_word(tokens[1], 32) ||
            !parse_integer(tokens[2], 1, 1000000, &exercise_id) ||
            !parse_integer(tokens[3], 1, 21, &weekly)) {
            printf("ERR INVALID\n");
            return;
        }
        result = mutation_prescribe(store, tokens[1], exercise_id, weekly);
        if (result == MUT_OK) {
            printf("OK PRESCRIBE %s %d\n", tokens[1], exercise_id);
        } else {
            print_error(result);
        }
        return;
    }
    if (strcmp(tokens[0], "LOG") == 0) {
        if (count != 5 || !valid_word(tokens[1], 32) ||
            !parse_integer(tokens[2], 1, 1000000, &exercise_id) ||
            !parse_integer(tokens[3], 0, 1000, &reps) ||
            !parse_integer(tokens[4], 0, 600, &minutes)) {
            printf("ERR INVALID\n");
            return;
        }
        result = mutation_log(store, tokens[1], exercise_id, reps, minutes);
        if (result == MUT_OK) {
            printf("OK LOG %s %d\n", tokens[1], exercise_id);
        } else {
            print_error(result);
        }
        return;
    }
    if (strcmp(tokens[0], "LIST") == 0) {
        if (count == 1) {
            query_print_list(store, NULL);
            return;
        }
        if (count == 2 && valid_condition(tokens[1])) {
            query_print_list(store, tokens[1]);
            return;
        }
        printf("ERR INVALID\n");
        return;
    }
    if (strcmp(tokens[0], "RANK") == 0) {
        if (count != 2 || !valid_word(tokens[1], 32)) {
            printf("ERR INVALID\n");
            return;
        }
        ranking_print(store, tokens[1]);
        return;
    }
    if (strcmp(tokens[0], "STATS") == 0) {
        if (count != 1) {
            printf("ERR INVALID\n");
            return;
        }
        analytics_print(store);
        return;
    }
    if (strcmp(tokens[0], "UNDO") == 0) {
        if (count != 1) {
            printf("ERR INVALID\n");
            return;
        }
        if (history_undo(store, action)) {
            printf("OK UNDO %s\n", action);
        } else {
            printf("ERR NO_HISTORY\n");
        }
        return;
    }
    printf("ERR INVALID\n");
}

int main(void) {
    Store store;
    char line[512];
    if (!store_init(&store)) {
        printf("ERR INTERNAL\n");
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = split_line(line, tokens, MAX_TOKENS);
        if (count < 0) {
            printf("ERR INVALID\n");
            continue;
        }
        if (count == 0) {
            continue;
        }
        if (strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        route(&store, tokens, count);
    }
    free(store.history);
    return 0;
}
