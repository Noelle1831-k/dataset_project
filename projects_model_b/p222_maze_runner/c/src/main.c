#include "common.h"

static void route_command(OperationEngine *engine, const char *command,
                          char **args, int arg_count) {
    KeyValues kv;
    if (!lex_is_command(command)) {
        lex_emit_error("UNKNOWN");
        return;
    }
    if (!lex_parse_keyvals(args, arg_count, &kv)) {
        lex_emit_error("BAD_ARG");
        return;
    }
    if (strcmp(command, "INIT") == 0) {
        ops_handle_init(engine, &kv);
        return;
    }
    if (strcmp(command, "MOVE") == 0) {
        ops_handle_move(engine, &kv);
        return;
    }
    if (strcmp(command, "COLLECT") == 0) {
        ops_handle_collect(engine, &kv);
        return;
    }
    if (strcmp(command, "UNDO") == 0) {
        ops_handle_undo(engine, &kv);
        return;
    }
    if (strcmp(command, "QUERY") == 0) {
        srch_handle_query(&engine->registry, &kv);
        return;
    }
    if (arg_count > 0) {
        lex_emit_error("BAD_ARG");
        return;
    }
    if (!engine->registry.ready) {
        lex_emit_error("NO_INIT");
        return;
    }
    if (strcmp(command, "STATE") == 0) {
        met_print_state(&engine->registry);
    } else if (strcmp(command, "SCORE") == 0) {
        met_print_score(&engine->registry);
    } else {
        met_print_stats(&engine->registry);
    }
}

int main(void) {
    OperationEngine engine;
    char line[LINE_LENGTH];
    char *tokens[MAX_TOKENS];
    char *args[MAX_TOKENS];
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        const char *command;
        int count;
        int arg_count;
        if (lex_is_blank(line)) {
            continue;
        }
        count = lex_tokenize(line, tokens, MAX_TOKENS);
        if (count <= 0) {
            if (count < 0) {
                lex_emit_error("BAD_ARG");
            }
            continue;
        }
        command = lex_split_command(tokens, count, args, &arg_count);
        if (command == NULL) {
            continue;
        }
        if (lex_is_exit_word(command)) {
            break;
        }
        route_command(&engine, command, args, arg_count);
    }
    return 0;
}
