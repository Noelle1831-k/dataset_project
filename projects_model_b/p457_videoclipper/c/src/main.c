#include "common.h"

static void emit(char (*lines)[VC_LINE_MAX], int count) {
    for (int index = 0; index < count; ++index) {
        printf("%s\n", lines[index]);
    }
}

static int handle_register(OperationEngine *engine, const LexLine *tokens,
                           char (*lines)[VC_LINE_MAX]) {
    if (tokens->count != 7) {
        snprintf(lines[0], VC_LINE_MAX, "ERR SYNTAX");
        return 1;
    }
    char id[VC_WORD_BUF];
    char source[VC_WORD_BUF];
    if (!lex_word(tokens->values[1], id) ||
        !lex_word(tokens->values[2], source)) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    int64_t values[4];
    for (int index = 0; index < 4; ++index) {
        if (!lex_i64(tokens->values[index + 3], &values[index])) {
            snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
            return 1;
        }
    }
    if (values[2] < INT_MIN || values[2] > INT_MAX) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    return ops_register(engine, id, source, values[0], values[1],
                        (int)values[2], values[3], lines,
                        VC_MAX_OUTPUT_LINES);
}

static int handle_update(OperationEngine *engine, const LexLine *tokens,
                         char (*lines)[VC_LINE_MAX]) {
    if (tokens->count != 6) {
        snprintf(lines[0], VC_LINE_MAX, "ERR SYNTAX");
        return 1;
    }
    char id[VC_WORD_BUF];
    if (!lex_word(tokens->values[1], id)) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    int64_t values[4];
    for (int index = 0; index < 4; ++index) {
        if (!lex_i64(tokens->values[index + 2], &values[index])) {
            snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
            return 1;
        }
    }
    if (values[2] < INT_MIN || values[2] > INT_MAX) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    return ops_update(engine, id, values[0], values[1],
                      (int)values[2], values[3], lines,
                      VC_MAX_OUTPUT_LINES);
}

static int handle_filter(OperationEngine *engine, const LexLine *tokens,
                         char (*lines)[VC_LINE_MAX]) {
    if (tokens->count != 7) {
        snprintf(lines[0], VC_LINE_MAX, "ERR SYNTAX");
        return 1;
    }
    char source[VC_WORD_BUF];
    if (strcmp(tokens->values[1], "*") == 0) {
        strcpy(source, "*");
    } else if (!lex_word(tokens->values[1], source)) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    int64_t minimum = 0;
    int64_t maximum = 0;
    int limit = 0;
    if (!lex_i64(tokens->values[2], &minimum) ||
        !lex_i64(tokens->values[3], &maximum) ||
        !lex_limit(tokens->values[6], &limit)) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    if (minimum < 0 || maximum < 0) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    if (!lex_sort_key(tokens->values[4]) ||
        !lex_order(tokens->values[5])) {
        snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
        return 1;
    }
    if (minimum > maximum) {
        snprintf(lines[0], VC_LINE_MAX, "ERR RANGE");
        return 1;
    }
    FilterQuery query;
    memset(&query, 0, sizeof(query));
    strcpy(query.source, source);
    query.min_len = minimum;
    query.max_len = maximum;
    strcpy(query.sort_key, tokens->values[4]);
    query.descending = strcmp(tokens->values[5], "desc") == 0;
    query.limit = limit;
    Clip rows[VC_FILTER_LIMIT_MAX];
    int total = 0;
    const int shown = srch_select(
        &engine->registry, &query, rows, VC_FILTER_LIMIT_MAX, &total
    );
    return met_filter(rows, shown, total, lines, VC_MAX_OUTPUT_LINES);
}

static int route(OperationEngine *engine, const LexLine *tokens,
                 char (*lines)[VC_LINE_MAX], bool *stop) {
    const char *command = tokens->values[0];
    *stop = false;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        *stop = true;
        return 0;
    }
    if (strcmp(command, "REGISTER") == 0) {
        return handle_register(engine, tokens, lines);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return handle_update(engine, tokens, lines);
    }
    if (strcmp(command, "REMOVE") == 0) {
        if (tokens->count != 2) {
            snprintf(lines[0], VC_LINE_MAX, "ERR SYNTAX");
            return 1;
        }
        char id[VC_WORD_BUF];
        if (!lex_word(tokens->values[1], id)) {
            snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
            return 1;
        }
        return ops_remove(engine, id, lines, VC_MAX_OUTPUT_LINES);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        if (tokens->count != 2) {
            snprintf(lines[0], VC_LINE_MAX, "ERR SYNTAX");
            return 1;
        }
        int64_t target = 0;
        if (!lex_i64(tokens->values[1], &target)) {
            snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
            return 1;
        }
        return ops_rollback(engine, target, lines, VC_MAX_OUTPUT_LINES);
    }
    if (strcmp(command, "FILTER") == 0) {
        return handle_filter(engine, tokens, lines);
    }
    if (strcmp(command, "REPORT") == 0) {
        if (tokens->count != 1) {
            snprintf(lines[0], VC_LINE_MAX, "ERR SYNTAX");
            return 1;
        }
        return met_report(engine->registry.items,
                          reg_size(&engine->registry),
                          lines, VC_MAX_OUTPUT_LINES);
    }
    if (strcmp(command, "INSPECT") == 0) {
        if (tokens->count != 2) {
            snprintf(lines[0], VC_LINE_MAX, "ERR SYNTAX");
            return 1;
        }
        char id[VC_WORD_BUF];
        if (!lex_word(tokens->values[1], id)) {
            snprintf(lines[0], VC_LINE_MAX, "ERR ARG");
            return 1;
        }
        const Clip *clip = reg_get_const(&engine->registry, id);
        if (clip == NULL) {
            snprintf(lines[0], VC_LINE_MAX, "ERR NOT_FOUND");
            return 1;
        }
        return met_inspect(clip, ops_revision(engine), lines,
                           VC_MAX_OUTPUT_LINES);
    }
    snprintf(lines[0], VC_LINE_MAX, "ERR UNKNOWN");
    return 1;
}

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    char input[1024];
    char lines[VC_MAX_OUTPUT_LINES][VC_LINE_MAX];
    while (fgets(input, (int)sizeof(input), stdin) != NULL) {
        LexLine tokens;
        lex_split(input, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        bool stop = false;
        const int count = route(&engine, &tokens, lines, &stop);
        emit(lines, count);
        if (stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
