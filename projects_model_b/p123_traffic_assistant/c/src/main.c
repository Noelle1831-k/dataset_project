#include "common.h"

static void main_emit(const char *text)
{
    printf("%s\n", text);
}

static void main_trim(char *line)
{
    size_t len = strlen(line);
    size_t start = 0;
    while (start < len && (line[start] == ' ' || line[start] == '\t' ||
                           line[start] == '\r' || line[start] == '\n')) {
        start += 1;
    }
    while (len > start && (line[len - 1] == ' ' || line[len - 1] == '\t' ||
                           line[len - 1] == '\r' || line[len - 1] == '\n')) {
        len -= 1;
    }
    if (start > 0) {
        memmove(line, line + start, len - start);
    }
    line[len - start] = '\0';
}

static void main_route(const Registry *reg, const ParsedLine *parsed)
{
    static const char *const PREFS[3] = {"FASTEST", "SAFEST", "BALANCED"};
    char src[17];
    char dst[17];
    char pref[16];
    char path[TEXT_MAX];
    int64_t cost = 0;
    int64_t hops = 0;
    StatusCode status;
    status = lex_name(parsed, "from", true, src, sizeof(src));
    if (status != ST_OK) {
        main_emit(st_text(status));
        return;
    }
    status = lex_name(parsed, "to", true, dst, sizeof(dst));
    if (status != ST_OK) {
        main_emit(st_text(status));
        return;
    }
    status = lex_enum(parsed, "pref", PREFS, 3, false, "FASTEST", pref,
                      sizeof(pref));
    if (status != ST_OK) {
        main_emit(st_text(status));
        return;
    }
    status = srch_route(reg, src, dst, pref, &cost, &hops, path, sizeof(path));
    if (status != ST_OK) {
        main_emit(st_text(status));
        return;
    }
    printf("ROUTE cost=%" PRId64 " hops=%" PRId64 " path=%s\n", cost, hops, path);
}

static void main_filter(const Registry *reg, const ParsedLine *parsed)
{
    static Segment rows[REG_MAX_ROWS];
    static char rendered[TEXT_MAX];
    int matched = 0;
    int kept = 0;
    int i;
    StatusCode status;
    status = srch_filter(reg, parsed, rows, REG_MAX_ROWS, &matched, &kept);
    if (status != ST_OK) {
        main_emit(st_text(status));
        return;
    }
    printf("MATCH n=%d\n", matched);
    for (i = 0; i < kept; i++) {
        dom_render(&rows[i], rendered, sizeof(rendered));
        main_emit(rendered);
    }
}

static void main_report(const Registry *reg, const ParsedLine *parsed)
{
    char report[TEXT_MAX * 2];
    StatusCode status;
    if (parsed->nfields > 0) {
        main_emit(st_text(ST_BAD_ARG));
        return;
    }
    status = met_report(reg, report, sizeof(report));
    if (status != ST_OK) {
        main_emit(st_text(status));
        return;
    }
    main_emit(report);
}

static void main_dispatch(OperationEngine *engine, const ParsedLine *parsed)
{
    char out[TEXT_MAX * 2];
    StatusCode status;
    if (strcmp(parsed->verb, "REGISTER") == 0) {
        status = ops_register(engine, parsed, out, sizeof(out));
    } else if (strcmp(parsed->verb, "UPDATE") == 0) {
        status = ops_update(engine, parsed, out, sizeof(out));
    } else if (strcmp(parsed->verb, "REMOVE") == 0) {
        status = ops_remove(engine, parsed, out, sizeof(out));
    } else if (strcmp(parsed->verb, "INSPECT") == 0) {
        status = ops_inspect(engine, parsed, out, sizeof(out));
    } else if (strcmp(parsed->verb, "ROLLBACK") == 0) {
        status = ops_rollback(engine, parsed, out, sizeof(out));
    } else if (strcmp(parsed->verb, "FILTER") == 0) {
        main_filter(&engine->reg, parsed);
        return;
    } else if (strcmp(parsed->verb, "ROUTE") == 0) {
        main_route(&engine->reg, parsed);
        return;
    } else if (strcmp(parsed->verb, "REPORT") == 0) {
        main_report(&engine->reg, parsed);
        return;
    } else {
        main_emit(st_text(ST_SYNTAX));
        return;
    }
    main_emit(status == ST_OK ? out : st_text(status));
}

int main(void)
{
    char line[TEXT_MAX];
    OperationEngine engine;
    ops_init(&engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        StatusCode status;
        main_trim(line);
        if (line[0] == '\0') {
            continue;
        }
        status = lex_parse_line(line, &parsed);
        if (status != ST_OK) {
            main_emit(st_text(status));
            continue;
        }
        if (strcmp(parsed.verb, "EXIT") == 0 ||
            strcmp(parsed.verb, "QUIT") == 0) {
            if (parsed.nfields > 0) {
                main_emit(st_text(ST_BAD_ARG));
                continue;
            }
            break;
        }
        main_dispatch(&engine, &parsed);
    }
    ops_free(&engine);
    return 0;
}
