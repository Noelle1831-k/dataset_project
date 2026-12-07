#include "app.h"

static void emit_mutation(State *state, const ParsedCommand *parsed) {
    ImageTable saved;
    char result[160];
    const char *args[MAX_ARGS];
    const char *error = NULL;
    int index = 0;
    for (index = 0; index < parsed->argc; index += 1) {
        args[index] = parsed->argv[index];
    }
    table_copy(&saved, &state->table);
    error = mutation_apply(state, parsed->command, args,
                           parsed->argc, result, sizeof(result));
    if (error != NULL) {
        printf("ERR %s\n", error);
        return;
    }
    history_record(state, parsed->command, &saved);
    printf("OK %s\n", result);
}

static void execute(State *state, const ParsedCommand *parsed) {
    const char *error = NULL;
    char label[16];
    long long limit = 0;
    if (is_mutation(parsed->command)) {
        emit_mutation(state, parsed);
        return;
    }
    if (strcmp(parsed->command, "UNDO") == 0) {
        error = history_undo(state, label, sizeof(label));
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            printf("OK UNDO %s\n", label);
        }
        return;
    }
    if (strcmp(parsed->command, "LIST") == 0) {
        const char *status = parsed->argc > 0 ? parsed->argv[0] : NULL;
        error = query_list(state, status);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
        return;
    }
    if (strcmp(parsed->command, "RANK") == 0) {
        error = parse_integer(parsed->argv[0], &limit);
        if (error != NULL) {
            printf("ERR %s\n", error);
            return;
        }
        error = rank_print(state, limit);
        if (error != NULL) {
            printf("ERR %s\n", error);
        }
        return;
    }
    if (strcmp(parsed->command, "STATS") == 0) {
        analytics_print(state);
    }
}

int main(void) {
    State *state = state_create();
    char line[MAX_LINE];
    if (state == NULL) {
        return 0;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedCommand parsed;
        const char *error = parse_command(line, &parsed);
        if (error != NULL) {
            printf("ERR %s\n", error);
            continue;
        }
        if (parsed.command[0] == '\0') {
            continue;
        }
        if (strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        execute(state, &parsed);
    }
    state_free(state);
    return 0;
}
