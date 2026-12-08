#include "common.h"

static const char *const kKeyNames[] = {"CONTRAST", "SCALE", "SEED", "OCTAVES"};
static const char *const kKindKeys[] = {"id", "contrast", "scale", "seed", "octaves"};
static const char *const kModeNames[] = {"ALL"};

const char *sta_code(StatusCode st) {
    switch (st) {
        case ST_OK:
            return "OK";
        case ST_BAD_ARG:
            return "ARG";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_EMPTY:
            return "EMPTY";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_BOUNDS:
            return "BOUNDS";
        case ST_DUPLICATE:
            return "DUPLICATE";
        case ST_ROLLBACK:
            return "ROLLBACK";
        default:
            break;
    }
    return "SYNTAX";
}

static void emit_error(OutBuf *out, StatusCode st) {
    ob_append(out, "ERR ");
    ob_append(out, sta_code(st));
    ob_newline(out);
}

static void route_leaderboard(const FieldPair *pairs, int npairs, OpsEngine *eng, OutBuf *out) {
    const char *raw = lex_field(pairs, npairs, "key");
    if (raw == NULL) {
        emit_error(out, ST_SYNTAX);
        return;
    }
    int index = 0;
    StatusCode st = lex_decode_mode(raw, kKeyNames, 4, &index);
    if (st != ST_OK) {
        emit_error(out, st);
        return;
    }
    int kind = index + 1;
    int64_t top = 3;
    const char *raw_top = lex_field(pairs, npairs, "top");
    if (raw_top != NULL) {
        st = lex_decode_int("top", raw_top, &top);
        if (st != ST_OK) {
            emit_error(out, st);
            return;
        }
    }
    Texture items[MAX_TEXTURES];
    int count = srch_top_k(&eng->reg, kind, top, items, MAX_TEXTURES);
    if (count == 0) {
        emit_error(out, ST_EMPTY);
        return;
    }
    met_format_leaderboard(kKindKeys[kind], items, count, out);
}

static void route_report(const FieldPair *pairs, int npairs, OpsEngine *eng, OutBuf *out) {
    const char *raw_id = lex_field(pairs, npairs, "id");
    const char *raw_mode = lex_field(pairs, npairs, "mode");
    if ((raw_id == NULL) == (raw_mode == NULL)) {
        emit_error(out, ST_BAD_ARG);
        return;
    }
    if (raw_mode != NULL) {
        int index = 0;
        StatusCode st = lex_decode_mode(raw_mode, kModeNames, 1, &index);
        if (st != ST_OK) {
            emit_error(out, st);
            return;
        }
        if (reg_count(&eng->reg) == 0) {
            emit_error(out, ST_EMPTY);
            return;
        }
        met_format_report_all(&eng->reg, out);
        return;
    }
    const Texture *tex = reg_get(&eng->reg, raw_id);
    if (tex == NULL) {
        emit_error(out, ST_NOT_FOUND);
        return;
    }
    met_format_report(tex, out);
}

static void route(const char *cmd, const FieldPair *pairs, int npairs, OpsEngine *eng, OutBuf *out) {
    StatusCode st;
    if (strcmp(cmd, "DEFINE") == 0) {
        st = ops_define(eng, pairs, npairs);
        if (st != ST_OK) {
            emit_error(out, st);
            return;
        }
        ob_appendf(out, "OK DEFINE id=%s\n", lex_field(pairs, npairs, "id"));
        return;
    }
    if (strcmp(cmd, "UPDATE") == 0) {
        st = ops_update(eng, pairs, npairs);
        if (st != ST_OK) {
            emit_error(out, st);
            return;
        }
        ob_appendf(out, "OK UPDATE id=%s\n", lex_field(pairs, npairs, "id"));
        return;
    }
    if (strcmp(cmd, "REMOVE") == 0) {
        st = ops_remove(eng, pairs, npairs);
        if (st != ST_OK) {
            emit_error(out, st);
            return;
        }
        ob_appendf(out, "OK REMOVE id=%s\n", lex_field(pairs, npairs, "id"));
        return;
    }
    if (strcmp(cmd, "ROLLBACK") == 0) {
        st = ops_rollback(eng, pairs, npairs);
        if (st != ST_OK) {
            emit_error(out, st);
            return;
        }
        ob_appendf(out, "OK ROLLBACK steps=%s restored=%d\n",
                   lex_field(pairs, npairs, "steps"), reg_count(&eng->reg));
        return;
    }
    if (strcmp(cmd, "FILTER") == 0) {
        Criteria crit;
        st = srch_collect(pairs, npairs, &crit);
        if (st != ST_OK) {
            emit_error(out, st);
            return;
        }
        Texture items[MAX_TEXTURES];
        int count = srch_select(&eng->reg, &crit, items, MAX_TEXTURES);
        met_format_filter(items, count, out);
        return;
    }
    if (strcmp(cmd, "LEADERBOARD") == 0) {
        route_leaderboard(pairs, npairs, eng, out);
        return;
    }
    if (strcmp(cmd, "REPORT") == 0) {
        route_report(pairs, npairs, eng, out);
        return;
    }
    emit_error(out, ST_SYNTAX);
}

void cli_handle_line(const char *text, OpsEngine *eng, OutBuf *out, bool *stop) {
    TokenList list;
    list.count = lex_tokenize(text, list.tokens, MAX_TOKENS);
    if (list.count == 0) {
        return;
    }
    char command[LEX_TOKEN_MAX];
    snprintf(command, sizeof command, "%s", list.tokens[0]);
    for (size_t i = 0; command[i] != '\0'; i += 1) {
        command[i] = (char)toupper((unsigned char)command[i]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        *stop = true;
        return;
    }
    FieldPair pairs[MAX_FIELDS];
    int npairs = 0;
    StatusCode st = lex_parse_pairs(list.tokens + 1, list.count - 1, pairs, &npairs);
    if (st != ST_OK) {
        emit_error(out, st);
        return;
    }
    st = lex_check_keys(command, pairs, npairs);
    if (st != ST_OK) {
        emit_error(out, st);
        return;
    }
    route(command, pairs, npairs, eng, out);
}

int cli_run(void) {
    static OpsEngine engine;
    ops_init(&engine);
    OutBuf out;
    ob_init(&out);
    char line[1024];
    while (fgets(line, sizeof line, stdin) != NULL) {
        size_t len = strlen(line);
        while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
            line[len - 1] = '\0';
            len -= 1;
        }
        bool stop = false;
        cli_handle_line(line, &engine, &out, &stop);
        if (stop) {
            break;
        }
    }
    if (out.len > 0) {
        fwrite(out.data, 1, out.len, stdout);
    }
    ob_free(&out);
    return 0;
}

int main(void) {
    return cli_run();
}
