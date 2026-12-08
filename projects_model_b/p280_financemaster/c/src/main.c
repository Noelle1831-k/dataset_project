#include "common.h"

#define OUTPUT_CAP 32768

static void emit_error(StatusCode code)
{
    char line[64];
    fmt_err(line, sizeof(line), code);
    printf("%s\n", line);
}

static void emit_code(StatusCode code, const char *text)
{
    (void)code;
    printf("ERR %s\n", text);
}

static bool optional_int(const ParamMap *params, const char *name,
                         int64_t fallback, int64_t *out)
{
    const char *text = lex_param(params, name);
    if (text == NULL) {
        *out = fallback;
        return true;
    }
    return lex_i64(text, out);
}

static bool cmd_init(Engine *engine, const ParamMap *params)
{
    const char *names[3] = {"cash", "revenue", "opex"};
    int64_t values[3];
    for (int index = 0; index < 3; index++) {
        const char *text = lex_param(params, names[index]);
        if (text == NULL) {
            emit_code(ST_BAD_ARG, "MISSING_ARG");
            return false;
        }
        if (!lex_i64(text, &values[index])) {
            emit_code(ST_BAD_ARG, "SYNTAX");
            return false;
        }
    }
    StatusCode code = ops_init(engine, values[0], values[1], values[2]);
    if (code != ST_OK) {
        emit_error(code);
        return false;
    }
    char line[160];
    fmt_init(line, sizeof(line), &engine->company);
    printf("%s\n", line);
    return false;
}

static bool cmd_act(Engine *engine, const ParamMap *params)
{
    const char *kind = lex_param(params, "kind");
    const char *amount_text = lex_param(params, "amount");
    int64_t amount;
    if (kind == NULL || amount_text == NULL) {
        emit_code(ST_BAD_ARG, "MISSING_ARG");
        return false;
    }
    if (!lex_i64(amount_text, &amount)) {
        emit_code(ST_BAD_ARG, "SYNTAX");
        return false;
    }
    StatusCode code = ops_act(engine, kind, amount);
    if (code != ST_OK) {
        emit_error(code);
        return false;
    }
    char line[160];
    fmt_act(line, sizeof(line), engine);
    printf("%s\n", line);
    return false;
}

static bool cmd_step(Engine *engine, const ParamMap *params)
{
    int64_t count;
    if (!optional_int(params, "n", 1, &count)) {
        emit_code(ST_BAD_ARG, "SYNTAX");
        return false;
    }
    StatusCode code = ops_step(engine, count);
    if (code != ST_OK) {
        emit_error(code);
        return false;
    }
    char line[192];
    fmt_step(line, sizeof(line), &engine->company);
    printf("%s\n", line);
    return false;
}

static bool cmd_undo(Engine *engine, const ParamMap *params)
{
    int64_t count;
    if (!optional_int(params, "n", 1, &count)) {
        emit_code(ST_BAD_ARG, "SYNTAX");
        return false;
    }
    StatusCode code = ops_undo(engine, count);
    if (code != ST_OK) {
        emit_error(code);
        return false;
    }
    char line[160];
    fmt_undo(line, sizeof(line), engine);
    printf("%s\n", line);
    return false;
}

static bool cmd_query(Engine *engine, const ParamMap *params)
{
    QueryOptions opts;
    int64_t limit;
    memset(&opts, 0, sizeof(opts));
    const char *kind_text = lex_param(params, "kind");
    if (kind_text != NULL) {
        char upper[32];
        lex_upper(upper, sizeof(upper), kind_text);
        if (upper[0] != '\0') {
            ActionKind kind;
            if (!dom_kind_of(upper, &kind)) {
                emit_code(ST_BAD_ARG, "UNKNOWN_KIND");
                return false;
            }
            opts.has_kind = true;
            opts.kind = kind;
        }
    }
    int64_t value;
    if (lex_param(params, "min") != NULL) {
        if (!lex_i64(lex_param(params, "min"), &value)) {
            emit_code(ST_BAD_ARG, "SYNTAX");
            return false;
        }
        opts.has_low = true;
        opts.low = value;
    }
    if (lex_param(params, "max") != NULL) {
        if (!lex_i64(lex_param(params, "max"), &value)) {
            emit_code(ST_BAD_ARG, "SYNTAX");
            return false;
        }
        opts.has_high = true;
        opts.high = value;
    }
    if (!optional_int(params, "limit", 0, &limit)) {
        emit_code(ST_BAD_ARG, "SYNTAX");
        return false;
    }
    if (limit < 0 || limit > 1000) {
        emit_error(ST_BAD_ARG);
        return false;
    }
    opts.limit = limit;
    const char *mode = lex_param(params, "sort");
    if (mode == NULL || mode[0] == '\0') {
        snprintf(opts.mode, sizeof(opts.mode), "id");
    } else {
        lex_lower(opts.mode, sizeof(opts.mode), mode);
    }
    if (strcmp(opts.mode, "id") != 0 && strcmp(opts.mode, "amount") != 0
        && strcmp(opts.mode, "top") != 0) {
        emit_code(ST_BAD_ARG, "SYNTAX");
        return false;
    }
    const char *status = lex_param(params, "status");
    if (status == NULL || status[0] == '\0') {
        snprintf(opts.status, sizeof(opts.status), "all");
    } else {
        lex_lower(opts.status, sizeof(opts.status), status);
    }
    if (strcmp(opts.status, "ok") != 0 && strcmp(opts.status, "void") != 0
        && strcmp(opts.status, "all") != 0) {
        emit_code(ST_BAD_ARG, "SYNTAX");
        return false;
    }
    const Action *rows[MAX_ACTIONS];
    size_t count = srch_run(&engine->registry, &opts, rows, MAX_ACTIONS);
    char output[OUTPUT_CAP];
    if (!fmt_query(output, sizeof(output), rows, count)) {
        emit_code(ST_BAD_ARG, "SYNTAX");
        return false;
    }
    printf("%s\n", output);
    return false;
}

static bool cmd_stats(Engine *engine)
{
    Stats stats;
    char line[256];
    met_compute(&engine->registry, &stats);
    fmt_stats(line, sizeof(line), &stats);
    printf("%s\n", line);
    return false;
}

static bool cmd_report(Engine *engine)
{
    StatusCode code = ops_report(engine);
    if (code != ST_OK) {
        emit_error(code);
        return false;
    }
    char output[OUTPUT_CAP];
    fmt_report(output, sizeof(output), engine);
    printf("%s\n", output);
    return false;
}

static bool handle(Engine *engine, const Token *tokens, int count)
{
    ParamMap params;
    char command[64];
    lex_args(tokens, count, command, sizeof(command), &params);
    if (command[0] == '\0') {
        emit_code(ST_BAD_ARG, "SYNTAX");
        return false;
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return true;
    }
    if (strcmp(command, "INIT") == 0) {
        return cmd_init(engine, &params);
    }
    if (!engine->ready) {
        emit_error(ST_NOT_INIT);
        return false;
    }
    if (strcmp(command, "ACT") == 0) {
        return cmd_act(engine, &params);
    }
    if (strcmp(command, "STEP") == 0) {
        return cmd_step(engine, &params);
    }
    if (strcmp(command, "UNDO") == 0) {
        return cmd_undo(engine, &params);
    }
    if (strcmp(command, "QUERY") == 0) {
        return cmd_query(engine, &params);
    }
    if (strcmp(command, "STATS") == 0) {
        return cmd_stats(engine);
    }
    if (strcmp(command, "REPORT") == 0) {
        return cmd_report(engine);
    }
    emit_code(ST_BAD_ARG, "UNKNOWN_CMD");
    return false;
}

int main(void)
{
    Engine engine;
    ops_init_engine(&engine);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Token tokens[MAX_TOKENS];
        int count = lex_split(line, tokens, MAX_TOKENS);
        if (count == 0) {
            continue;
        }
        if (handle(&engine, tokens, count)) {
            break;
        }
    }
    return 0;
}
