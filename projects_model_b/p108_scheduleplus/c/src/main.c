#include "common.h"

#define MAX_TOKENS 32

static void emit_error(StatusCode code)
{
    printf("ERR %s\n", lex_code(code));
}

static int apply_pairs(Registry *reg, Journal *log, char **tokens, int count,
                       const char *const *keys, int key_count,
                       StatusCode (*action)(Registry *, Journal *, const PairMap *))
{
    PairMap pairs;
    StatusCode code = lex_pairs(tokens, count, keys, key_count, &pairs);
    if (code != ST_OK) {
        emit_error(code);
        return 0;
    }
    code = action(reg, log, &pairs);
    if (code != ST_OK) {
        emit_error(code);
    }
    return 0;
}

static int inspect_pairs(const Registry *reg, char **tokens, int count)
{
    PairMap pairs;
    StatusCode code = lex_pairs(tokens, count, ops_id_keys(), 1, &pairs);
    if (code != ST_OK) {
        emit_error(code);
        return 0;
    }
    code = ops_inspect(reg, &pairs);
    if (code != ST_OK) {
        emit_error(code);
    }
    return 0;
}

static int filter_pairs(const Registry *reg, char **tokens, int count)
{
    static const char *const FILTER_KEYS[] = {"key", "op", "val"};
    PairMap pairs;
    StatusCode code = lex_pairs(tokens, count, FILTER_KEYS, 3, &pairs);
    if (code != ST_OK) {
        emit_error(code);
        return 0;
    }
    code = srch_filter(reg, &pairs);
    if (code != ST_OK) {
        emit_error(code);
    }
    return 0;
}

static int dispatch(Registry *reg, Journal *log, const char *command, char **tokens, int count)
{
    if (strcmp(command, "ADD") == 0) {
        return apply_pairs(reg, log, tokens, count, ops_add_keys(), ops_add_key_count(), ops_add);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return apply_pairs(reg, log, tokens, count, ops_update_keys(), 7, ops_update);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return apply_pairs(reg, log, tokens, count, ops_id_keys(), 1, ops_remove);
    }
    if (strcmp(command, "INSPECT") == 0) {
        return inspect_pairs(reg, tokens, count);
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return apply_pairs(reg, log, tokens, count, ops_rollback_keys(), 1, ops_rollback);
    }
    if (strcmp(command, "FILTER") == 0) {
        return filter_pairs(reg, tokens, count);
    }
    if (strcmp(command, "PLAN") == 0 || strcmp(command, "REPORT") == 0) {
        StatusCode code = ST_OK;
        if (count != 0) {
            emit_error(ST_SYNTAX);
            return 0;
        }
        code = strcmp(command, "PLAN") == 0 ? srch_plan(reg) : met_report(reg);
        if (code != ST_OK) {
            emit_error(code);
        }
        return 0;
    }
    emit_error(ST_UNKNOWN);
    return 0;
}

int main(void)
{
    Registry reg;
    Journal log;
    char line[8192];
    char *tokens[MAX_TOKENS];
    reg.count = 0;
    if (jrn_init(&log) != ST_OK) {
        return 1;
    }
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count < 0) {
            emit_error(ST_SYNTAX);
            continue;
        }
        if (count == 0) {
            continue;
        }
        lex_upper(tokens[0]);
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        dispatch(&reg, &log, tokens[0], tokens + 1, count - 1);
    }
    jrn_free(&log);
    return 0;
}
