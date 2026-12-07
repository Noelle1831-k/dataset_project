#include "app.h"

static const char *numeric_error(char **tokens, int token_count, int arg_count) {
    if (token_count != arg_count + 1) {
        return "ERR ARGS";
    }
    int index = 1;
    while (index <= arg_count) {
        long long value = 0;
        if (!parse_int(tokens[index], &value)) {
            return "ERR NUM";
        }
        index += 1;
    }
    return "";
}

static void uppercase(char *text) {
    int index = 0;
    while (text[index] != '\0') {
        text[index] = (char)toupper((unsigned char)text[index]);
        index += 1;
    }
}

static bool dispatch(State *state, char **tokens, int token_count) {
    char command[64];
    snprintf(command, sizeof(command), "%s", tokens[0]);
    uppercase(command);
    char output[512];
    if (strcmp(command, "QUIT") == 0) {
        if (token_count != 1) {
            printf("ERR ARGS\n");
            return true;
        }
        printf("OK QUIT\n");
        return false;
    }
    if (strcmp(command, "INIT") == 0) {
        if (token_count != 1) {
            printf("ERR ARGS\n");
            return true;
        }
        state->count = 0;
        history_clear(state);
        printf("OK INIT\n");
        return true;
    }
    if (strcmp(command, "ADD") == 0 || strcmp(command, "UPDATE") == 0) {
        const char *error = numeric_error(tokens, token_count, 4);
        if (*error != '\0') {
            printf("%s\n", error);
            return true;
        }
        long long values[4];
        numeric_args(tokens, 4, values);
        if (strcmp(command, "ADD") == 0) {
            add_quest(state, (int)values[0], (int)values[1], (int)values[2],
                      (int)values[3], output, sizeof(output));
        } else {
            update_quest(state, (int)values[0], (int)values[1], (int)values[2],
                         (int)values[3], output, sizeof(output));
        }
        printf("%s\n", output);
        return true;
    }
    if (strcmp(command, "ACT") == 0) {
        const char *error = numeric_error(tokens, token_count, 2);
        if (*error != '\0') {
            printf("%s\n", error);
            return true;
        }
        long long values[2];
        numeric_args(tokens, 2, values);
        apply_act(state, (int)values[0], (int)values[1], output, sizeof(output));
        printf("%s\n", output);
        return true;
    }
    if (strcmp(command, "REMOVE") == 0) {
        const char *error = numeric_error(tokens, token_count, 1);
        if (*error != '\0') {
            printf("%s\n", error);
            return true;
        }
        long long values[1];
        numeric_args(tokens, 1, values);
        remove_quest(state, (int)values[0], output, sizeof(output));
        printf("%s\n", output);
        return true;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (token_count != 1) {
            printf("ERR ARGS\n");
            return true;
        }
        if (!history_available(state)) {
            printf("ERR NO_HISTORY\n");
            return true;
        }
        history_undo(state);
        printf("OK UNDO\n");
        return true;
    }
    if (strcmp(command, "VIEW") == 0) {
        ViewRequest request;
        if (!parse_view(tokens, token_count, &request)) {
            printf("ERR ARGS\n");
            return true;
        }
        if (strcmp(request.mode, "id") == 0) {
            render_one(state, (int)request.value, output, sizeof(output));
            printf("%s\n", output);
        } else if (strcmp(request.mode, "rank") == 0) {
            Quest ranked[MAX_QUESTS];
            int count = top_quests(state, (int)request.value, ranked, MAX_QUESTS);
            int index = 0;
            while (index < count) {
                format_rank_line(index + 1, &ranked[index], output, sizeof(output));
                printf("%s\n", output);
                index += 1;
            }
        } else if (strcmp(request.mode, "stats") == 0) {
            format_stats(state, output, sizeof(output));
            printf("%s\n", output);
        } else {
            Quest selected[MAX_QUESTS];
            int count = select_quests(state, request.mode, selected, MAX_QUESTS);
            int index = 0;
            while (index < count) {
                format_quest(&selected[index], output, sizeof(output));
                printf("%s\n", output);
                index += 1;
            }
        }
        return true;
    }
    printf("ERR UNKNOWN_CMD\n");
    return true;
}

int main(void) {
    State state;
    init_state(&state);
    char line[2048];
    bool running = true;
    while (running && fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        running = dispatch(&state, tokens, count);
    }
    free_state(&state);
    return 0;
}
