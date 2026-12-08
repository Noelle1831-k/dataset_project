#include "common.h"

typedef struct {
    bool ok;
    char error[OUTPUT_LEN];
    char ident[16];
    char hex_code[8];
    char role[16];
    bool role_given;
} Decoded;

static void output_one(Output *out, const char *text) {
    out->count = 0;
    snprintf(out->lines[0], OUTPUT_LEN, "%s", text);
    out->count = 1;
}

static Decoded parse_define(const char **args, int argc) {
    Decoded parsed;
    memset(&parsed, 0, sizeof(parsed));
    if (argc != 3) {
        snprintf(parsed.error, sizeof(parsed.error), "%s", "ERR ARITY");
        return parsed;
    }
    if (!lex_decode_id(args[0], parsed.ident, sizeof(parsed.ident))) {
        snprintf(parsed.error, sizeof(parsed.error), "%s", "ERR BAD_ID");
        return parsed;
    }
    if (!lex_decode_hex(args[1], parsed.hex_code, sizeof(parsed.hex_code))) {
        snprintf(parsed.error, sizeof(parsed.error), "%s", "ERR BAD_HEX");
        return parsed;
    }
    if (!lex_decode_role(args[2], parsed.role, sizeof(parsed.role))) {
        snprintf(parsed.error, sizeof(parsed.error), "%s", "ERR BAD_ROLE");
        return parsed;
    }
    parsed.ok = true;
    parsed.role_given = true;
    return parsed;
}

static Decoded parse_update(const char **args, int argc) {
    Decoded parsed;
    memset(&parsed, 0, sizeof(parsed));
    if (argc != 2 && argc != 3) {
        snprintf(parsed.error, sizeof(parsed.error), "%s", "ERR ARITY");
        return parsed;
    }
    if (!lex_decode_id(args[0], parsed.ident, sizeof(parsed.ident))) {
        snprintf(parsed.error, sizeof(parsed.error), "%s", "ERR BAD_ID");
        return parsed;
    }
    if (!lex_decode_hex(args[1], parsed.hex_code, sizeof(parsed.hex_code))) {
        snprintf(parsed.error, sizeof(parsed.error), "%s", "ERR BAD_HEX");
        return parsed;
    }
    if (argc == 3) {
        if (!lex_decode_role(args[2], parsed.role, sizeof(parsed.role))) {
            snprintf(parsed.error, sizeof(parsed.error), "%s", "ERR BAD_ROLE");
            return parsed;
        }
        parsed.role_given = true;
    }
    parsed.ok = true;
    return parsed;
}

bool ops_init(OperationEngine *engine, Registry *repo, Journal *journal) {
    engine->repo = repo;
    engine->journal = journal;
    return repo != NULL && journal != NULL;
}

static void record_state(OperationEngine *engine, const char *label) {
    size_t count = 0;
    Color *snapshot = reg_snapshot(engine->repo, &count);
    jrn_record(engine->journal, label, snapshot, count);
    free(snapshot);
}

void ops_define(OperationEngine *engine, const char **args, int argc, Output *out) {
    const Decoded parsed = parse_define(args, argc);
    if (!parsed.ok) {
        output_one(out, parsed.error);
        return;
    }
    if (reg_has(engine->repo, parsed.ident)) {
        output_one(out, "ERR DUP_ID");
        return;
    }
    Color color;
    if (!dom_build(parsed.ident, parsed.hex_code, parsed.role, &color)) {
        output_one(out, "ERR BAD_ARG");
        return;
    }
    record_state(engine, "DEFINE");
    reg_add(engine->repo, &color);
    char line[OUTPUT_LEN];
    snprintf(line, sizeof(line), "OK DEFINED %s", parsed.ident);
    output_one(out, line);
}

void ops_update(OperationEngine *engine, const char **args, int argc, Output *out) {
    Decoded parsed = parse_update(args, argc);
    if (!parsed.ok) {
        output_one(out, parsed.error);
        return;
    }
    Color *existing = reg_get(engine->repo, parsed.ident);
    if (existing == NULL) {
        output_one(out, "ERR NOT_FOUND");
        return;
    }
    if (!parsed.role_given) {
        snprintf(parsed.role, sizeof(parsed.role), "%s", existing->role);
    }
    Color color;
    if (!dom_build(parsed.ident, parsed.hex_code, parsed.role, &color)) {
        output_one(out, "ERR BAD_ARG");
        return;
    }
    record_state(engine, "UPDATE");
    reg_replace(engine->repo, &color);
    char line[OUTPUT_LEN];
    snprintf(line, sizeof(line), "OK UPDATED %s", parsed.ident);
    output_one(out, line);
}

void ops_remove(OperationEngine *engine, const char **args, int argc, Output *out) {
    if (argc != 1) {
        output_one(out, "ERR ARITY");
        return;
    }
    char ident[16];
    if (!lex_decode_id(args[0], ident, sizeof(ident))) {
        output_one(out, "ERR BAD_ID");
        return;
    }
    if (!reg_has(engine->repo, ident)) {
        output_one(out, "ERR NOT_FOUND");
        return;
    }
    record_state(engine, "REMOVE");
    reg_remove(engine->repo, ident);
    char line[OUTPUT_LEN];
    snprintf(line, sizeof(line), "OK REMOVED %s", ident);
    output_one(out, line);
}

void ops_rollback(OperationEngine *engine, const char **args, int argc, Output *out) {
    if (argc != 1) {
        output_one(out, "ERR ARITY");
        return;
    }
    int64_t steps = 0;
    if (!lex_decode_int(args[0], 1, 1000000, &steps)) {
        output_one(out, "ERR BAD_ARG");
        return;
    }
    if (jrn_available(engine->journal) == 0) {
        output_one(out, "ERR EMPTY");
        return;
    }
    const int actual = jrn_rewind(engine->journal, (int)steps, engine->repo);
    char line[OUTPUT_LEN];
    snprintf(line, sizeof(line), "OK ROLLBACK %d", actual);
    output_one(out, line);
}
