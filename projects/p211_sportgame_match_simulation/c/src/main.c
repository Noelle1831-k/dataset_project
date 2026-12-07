#include "app.h"

static void report_error(const char *code) {
    if (code != NULL) {
        printf("ERR %s\n", code);
    }
}

void dispatch_line(MatchState *state, History *history, const char *line) {
    Tokens tokens;
    split_line(line, &tokens);
    if (tokens.count == 0) {
        return;
    }
    char command[16];
    upper_copy(tokens.items[0], command, sizeof(command));
    Tokens args;
    args.count = tokens.count - 1;
    for (int index = 0; index < args.count; index += 1) {
        copy_text(args.items[index], TOKEN_CAP, tokens.items[index + 1]);
    }
    if (strcmp(command, "QUIT") == 0) {
        return;
    }
    if (strcmp(command, "INIT") == 0) {
        const char *error = init_match(state, &args);
        if (error != NULL) {
            report_error(error);
            return;
        }
        history_reset(history);
        return;
    }
    if (strcmp(command, "SIGN") == 0) {
        report_error(sign_player(state, &args));
        return;
    }
    if (strcmp(command, "ACT") == 0) {
        report_error(act_tick(state, &args, history));
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        report_error(history_undo(history, state));
        return;
    }
    if (strcmp(command, "STATE") == 0) {
        if (args.count != 0) {
            printf("ERR ARGS\n");
            return;
        }
        if (!state->ready) {
            printf("ERR NOINIT\n");
            return;
        }
        print_state(state);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        query_command(state, &args);
        return;
    }
    if (strcmp(command, "RANK") == 0) {
        rank_command(state, &args);
        return;
    }
    if (strcmp(command, "STATS") == 0) {
        stats_command(state, &args);
        return;
    }
    printf("ERR UNKNOWN\n");
}

int main(void) {
    MatchState state = state_new();
    History history;
    history_init(&history);
    char line[LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Tokens tokens;
        split_line(line, &tokens);
        if (tokens.count > 0) {
            char command[16];
            upper_copy(tokens.items[0], command, sizeof(command));
            if (strcmp(command, "QUIT") == 0) {
                break;
            }
        }
        dispatch_line(&state, &history, line);
    }
    history_dispose(&history);
    return 0;
}
