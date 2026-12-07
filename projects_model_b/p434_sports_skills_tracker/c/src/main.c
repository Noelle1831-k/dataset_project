#include "common.h"

static StatusCode syntax_error(void) {
    printf("ERR SYNTAX\n");
    return ST_SYNTAX;
}

static StatusCode arg_error(void) {
    printf("ERR ARG\n");
    return ST_BAD_ARG;
}

int cli_route(OperationEngine *engine, const char *command, const TokenList *tokens) {
    if (strcmp(command, "REGISTER") == 0) return (int)ops_register(engine, tokens);
    if (strcmp(command, "LOG") == 0) return (int)ops_log(engine, tokens);
    if (strcmp(command, "UPDATE") == 0) return (int)ops_update(engine, tokens);
    if (strcmp(command, "REMOVE") == 0) return (int)ops_remove(engine, tokens);
    if (strcmp(command, "ROLLBACK") == 0) return (int)ops_rollback(engine, tokens);
    if (strcmp(command, "FILTER") == 0) {
        KvList kv;
        if (!lex_split_kv(tokens, &kv)) return (int)syntax_error();
        for (int i = 0; i < kv.count; i++) {
            const char *key = kv.items[i].key;
            if (strcmp(key, "sport") != 0 && strcmp(key, "level") != 0 &&
                strcmp(key, "min") != 0 && strcmp(key, "sort") != 0) return (int)syntax_error();
        }
        FilterSpec spec;
        memset(&spec, 0, sizeof(spec));
        snprintf(spec.order, sizeof(spec.order), "mastery");
        const char *sport = lex_kv_get(&kv, "sport");
        if (sport != NULL) {
            if (!lex_valid_atom(sport)) return (int)arg_error();
            spec.has_sport = true;
            snprintf(spec.sport, sizeof(spec.sport), "%s", sport);
        }
        const char *level = lex_kv_get(&kv, "level");
        if (level != NULL) {
            if (!lex_bounded_int(level, 1, 5, &spec.level)) return (int)arg_error();
            spec.has_level = true;
        }
        const char *minimum = lex_kv_get(&kv, "min");
        if (minimum != NULL) {
            if (!lex_bounded_int(minimum, 0, 10000, &spec.minimum)) return (int)arg_error();
            spec.has_min = true;
        }
        const char *order = lex_kv_get(&kv, "sort");
        if (order != NULL) {
            if (strcmp(order, "mastery") != 0 && strcmp(order, "id") != 0 &&
                strcmp(order, "reps") != 0) return (int)arg_error();
            snprintf(spec.order, sizeof(spec.order), "%s", order);
        }
        Skill *rows = NULL;
        size_t count = 0;
        srch_filter(&engine->registry, &spec, &rows, &count);
        met_print_filter(rows, count);
        free(rows);
        return (int)ST_OK;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        int64_t limit = 5;
        if (tokens->count > 0) {
            KvList kv;
            if (!lex_split_kv(tokens, &kv) || kv.count != 1 ||
                strcmp(kv.items[0].key, "k") != 0) return (int)syntax_error();
            if (!lex_bounded_int(kv.items[0].value, 1, 100, &limit)) return (int)arg_error();
        }
        Skill *rows = NULL;
        size_t count = 0;
        srch_leaderboard(&engine->registry, limit, &rows, &count);
        met_print_board(rows, count);
        free(rows);
        return (int)ST_OK;
    }
    printf("ERR COMMAND\n");
    return (int)ST_UNKNOWN;
}

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    char line[MAX_LINE + 2];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        lex_trim(line);
        if (line[0] == '\0') continue;
        char command[32];
        TokenList args;
        if (lex_decode_command(line, command, &args) != ST_OK) continue;
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        cli_route(&engine, command, &args);
    }
    ops_free(&engine);
    return 0;
}
