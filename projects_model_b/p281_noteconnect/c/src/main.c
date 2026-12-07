#include "common.h"

static const char *status_text(StatusCode status) {
    switch (status) {
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EXISTS:
        return "EXISTS";
    case ST_RANGE:
        return "RANGE";
    case ST_UNKNOWN:
        return "UNKNOWN";
    case ST_EMPTY:
        return "EMPTY";
    case ST_OK:
    default:
        return "OK";
    }
}

static void emit_error(StatusCode status) {
    printf("ERR %s\n", status_text(status));
}

static bool valid_id(const char *id) {
    return lex_valid_name(id, NC_ID_MAX);
}

static void run_command(OperationEngine *engine, const Tokens *tokens) {
    if (lex_command_is(tokens, "ADD")) {
        if (!lex_arity(tokens, 5)) {
            emit_error(ST_SYNTAX);
            return;
        }
        if (!valid_id(tokens->items[1]) || !lex_valid_name(tokens->items[2], NC_WORD_MAX) ||
            !lex_valid_name(tokens->items[3], NC_WORD_MAX)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        int64_t score = 0;
        if (lex_parse_uint(tokens->items[4], NC_MIN_SCORE, NC_MAX_SCORE, &score) != ST_OK) {
            emit_error(ST_BAD_ARG);
            return;
        }
        StatusCode status = ops_add(engine, tokens->items[1], tokens->items[2],
                                    tokens->items[3], score);
        if (status != ST_OK) {
            emit_error(status);
            return;
        }
        printf("OK ADD %s\n", tokens->items[1]);
        if (dom_should_alert(score)) {
            printf("ALERT %s HIGH\n", tokens->items[1]);
        }
        return;
    }
    if (lex_command_is(tokens, "LINK")) {
        if (!lex_arity(tokens, 3)) {
            emit_error(ST_SYNTAX);
            return;
        }
        if (!valid_id(tokens->items[1]) || !valid_id(tokens->items[2])) {
            emit_error(ST_BAD_ARG);
            return;
        }
        StatusCode status = ops_link(engine, tokens->items[1], tokens->items[2]);
        if (status != ST_OK) {
            emit_error(status);
            return;
        }
        printf("OK LINK %s %s\n", tokens->items[1], tokens->items[2]);
        return;
    }
    if (lex_command_is(tokens, "UPDATE")) {
        if (!lex_arity(tokens, 4)) {
            emit_error(ST_SYNTAX);
            return;
        }
        if (!valid_id(tokens->items[1]) || !lex_valid_name(tokens->items[2], NC_WORD_MAX)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        int64_t score = 0;
        if (lex_parse_uint(tokens->items[3], NC_MIN_SCORE, NC_MAX_SCORE, &score) != ST_OK) {
            emit_error(ST_BAD_ARG);
            return;
        }
        StatusCode status = ops_update(engine, tokens->items[1], tokens->items[2], score);
        if (status != ST_OK) {
            emit_error(status);
            return;
        }
        printf("OK UPDATE %s\n", tokens->items[1]);
        if (dom_should_alert(score)) {
            printf("ALERT %s HIGH\n", tokens->items[1]);
        }
        return;
    }
    if (lex_command_is(tokens, "REMOVE")) {
        if (!lex_arity(tokens, 2)) {
            emit_error(ST_SYNTAX);
            return;
        }
        if (!valid_id(tokens->items[1])) {
            emit_error(ST_BAD_ARG);
            return;
        }
        StatusCode status = ops_remove(engine, tokens->items[1]);
        if (status != ST_OK) {
            emit_error(status);
            return;
        }
        printf("OK REMOVE %s notes=%zu\n", tokens->items[1], reg_count(engine->reg));
        return;
    }
    if (lex_command_is(tokens, "ROLLBACK")) {
        if (!lex_arity(tokens, 2)) {
            emit_error(ST_SYNTAX);
            return;
        }
        int64_t steps = 0;
        if (lex_parse_uint(tokens->items[1], 1, 10000, &steps) != ST_OK) {
            emit_error(ST_BAD_ARG);
            return;
        }
        StatusCode status = ops_rollback(engine, (size_t)steps);
        if (status != ST_OK) {
            emit_error(status);
            return;
        }
        printf("OK ROLLBACK %" PRId64 " notes=%zu\n", steps, reg_count(engine->reg));
        return;
    }
    if (lex_command_is(tokens, "CONNECT")) {
        if (!lex_arity(tokens, 3)) {
            emit_error(ST_SYNTAX);
            return;
        }
        if (!valid_id(tokens->items[1])) {
            emit_error(ST_BAD_ARG);
            return;
        }
        int64_t depth = 0;
        if (lex_parse_uint(tokens->items[2], 0, NC_MAX_DEPTH, &depth) != ST_OK) {
            emit_error(ST_BAD_ARG);
            return;
        }
        if (!reg_has(engine->reg, tokens->items[1])) {
            emit_error(ST_NOT_FOUND);
            return;
        }
        Traversal result;
        StatusCode status = srch_traverse(engine->reg, tokens->items[1],
                                          (size_t)depth, &result);
        if (status != ST_OK) {
            emit_error(status);
            return;
        }
        printf("OK CONNECT %s\n", tokens->items[1]);
        printf("NETWORK nodes=%zu edges=%zu\n", result.nodes, result.edges);
        for (size_t level = 0; level < result.level_count; ++level) {
            printf("LEVEL %zu", result.levels[level].depth);
            for (size_t index = 0; index < result.levels[level].count; ++index) {
                printf(" %s", result.levels[level].ids[index]);
            }
            printf("\n");
        }
        srch_traverse_free(&result);
        return;
    }
    if (lex_command_is(tokens, "REPORT")) {
        if (!lex_arity(tokens, 4)) {
            emit_error(ST_SYNTAX);
            return;
        }
        if (!lex_valid_name(tokens->items[1], NC_WORD_MAX)) {
            emit_error(ST_BAD_ARG);
            return;
        }
        int64_t minimum = 0;
        int64_t limit = 0;
        if (lex_parse_uint(tokens->items[2], NC_MIN_SCORE, NC_MAX_SCORE, &minimum) != ST_OK ||
            lex_parse_uint(tokens->items[3], 1, NC_MAX_TOP, &limit) != ST_OK) {
            emit_error(ST_BAD_ARG);
            return;
        }
        NoteList selected;
        srch_filter(engine->reg, tokens->items[1], minimum, &selected);
        printf("OK REPORT count=%zu\n", selected.count);
        srch_rank(&selected);
        met_render(&selected, (size_t)limit);
        srch_list_free(&selected);
        return;
    }
    emit_error(ST_UNKNOWN);
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);

    char line[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (lex_blank(line)) {
            continue;
        }
        if (lex_exact_word(line, "EXIT") || lex_exact_word(line, "QUIT")) {
            break;
        }
        Tokens tokens;
        StatusCode status = lex_line(line, &tokens);
        if (status != ST_OK) {
            emit_error(status);
            continue;
        }
        run_command(&engine, &tokens);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
