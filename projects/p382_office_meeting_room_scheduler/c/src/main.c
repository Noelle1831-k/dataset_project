#include "app.h"

static void emit_error(const char *code) {
    printf("ERR %s\n", code);
}

static void finish_mutation(History *history, const MutationResult *result) {
    if (result->error != NULL) {
        history_discard(history);
        emit_error(result->error);
        return;
    }
    printf("%s\n", result->line);
}

static int dispatch(Store *store, History *history, char **tokens, int count) {
    char *command = parser_command(tokens[0]);
    if (strcmp(command, "QUIT") == 0) {
        return 0;
    }
    long long args[8];
    if (strcmp(command, "ROOM") == 0) {
        if (!parse_uint_args(tokens, count, 3, 1, args)) {
            emit_error(count != 4 ? "SYNTAX" : "ARG");
            return 1;
        }
        history_capture_room(history, store, args[0]);
        MutationResult result = room_command(store, args[0], args[1], args[2]);
        finish_mutation(history, &result);
        return 1;
    }
    if (strcmp(command, "BOOK") == 0) {
        if (!parse_uint_args(tokens, count, 5, 1, args)) {
            emit_error(count != 6 ? "SYNTAX" : "ARG");
            return 1;
        }
        history_capture_book(history, store, args[0]);
        MutationResult result =
            book_command(store, args[0], args[1], args[2], args[3], args[4]);
        finish_mutation(history, &result);
        return 1;
    }
    if (strcmp(command, "CANCEL") == 0) {
        if (!parse_uint_args(tokens, count, 1, 1, args)) {
            emit_error(count != 2 ? "SYNTAX" : "ARG");
            return 1;
        }
        history_capture_cancel(history, store, args[0]);
        MutationResult result = cancel_command(store, args[0]);
        finish_mutation(history, &result);
        return 1;
    }
    if (strcmp(command, "MOVE") == 0) {
        if (!parse_uint_args(tokens, count, 4, 1, args)) {
            emit_error(count != 5 ? "SYNTAX" : "ARG");
            return 1;
        }
        history_capture_move(history, store, args[0]);
        MutationResult result =
            move_command(store, args[0], args[1], args[2], args[3]);
        finish_mutation(history, &result);
        return 1;
    }
    if (strcmp(command, "QUERY") == 0) {
        if (!parse_uint_args(tokens, count, 3, 1, args)) {
            emit_error(count != 4 ? "SYNTAX" : "ARG");
            return 1;
        }
        if (store_room(store, args[0]) == NULL) {
            emit_error("ROOM_NOT_FOUND");
            return 1;
        }
        const char *time_error = validate_interval(args[1], args[2]);
        if (time_error != NULL) {
            emit_error(time_error);
            return 1;
        }
        query_print(store, args[0], args[1], args[2]);
        return 1;
    }
    if (strcmp(command, "RANK") == 0) {
        if (!parse_uint_args(tokens, count, 1, 1, args)) {
            emit_error(count != 2 ? "SYNTAX" : "ARG");
            return 1;
        }
        if (args[0] <= 0) {
            emit_error("RANGE");
            return 1;
        }
        ranking_print(store, args[0]);
        return 1;
    }
    if (strcmp(command, "STATS") == 0) {
        if (count != 1) {
            emit_error("SYNTAX");
            return 1;
        }
        analytics_print(store);
        return 1;
    }
    if (strcmp(command, "UNDO") == 0) {
        if (count != 1) {
            emit_error("SYNTAX");
            return 1;
        }
        const char *action = history_undo(history, store);
        if (action == NULL) {
            emit_error("NO_UNDO");
        } else {
            printf("OK UNDO %s\n", action);
        }
        return 1;
    }
    emit_error("UNKNOWN");
    return 1;
}

int main(void) {
    Store store;
    History history;
    memset(&store, 0, sizeof(store));
    memset(&history, 0, sizeof(history));
    char line[LINE_SIZE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int count = parser_tokenize(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (!dispatch(&store, &history, tokens, count)) {
            break;
        }
    }
    return 0;
}
