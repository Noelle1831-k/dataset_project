#include "common.h"

static void print_status(StatusCode status) {
    printf("ERR %s\n", sts_name(status));
}

static StatusCode handle_report(Engine *engine, const ParsedLine *line) {
    const char *scope = lex_value(line, "scope");
    if (scope == NULL) return ST_BAD_ARG;
    ParsedLine rest;
    lex_without_key(&rest, line, "scope");
    char text[2048];
    if (strcmp(scope, "state") == 0) {
        if (rest.npairs != 0) return ST_BAD_ARG;
        printf("STATE name=%s round=%" PRId64 " count=%d history=%d\n", engine->name,
            engine->round, reg_count(&engine->reg), engine->journal.count);
        return ST_OK;
    }
    if (strcmp(scope, "inspect") == 0) {
        if (rest.npairs != 1 || !lex_has(&rest, "id")) return ST_BAD_ARG;
        Territory *item = reg_get(&engine->reg, lex_value(&rest, "id"));
        if (item == NULL) return ST_NOT_FOUND;
        met_render_territory(item, text, sizeof(text));
        printf("%s\n", text);
        return ST_OK;
    }
    if (strcmp(scope, "filter") == 0) {
        const Territory *rows[DOM_MAX_TERRITORIES];
        int count = 0;
        StatusCode status = srch_filter(&engine->reg, &rest, rows, &count);
        if (status != ST_OK) return status;
        printf("FILTER count=%d\n", count);
        for (int i = 0; i < count; i++) {
            met_render_row(rows[i], text, sizeof(text));
            printf("%s\n", text);
        }
        return ST_OK;
    }
    if (strcmp(scope, "rank") == 0) {
        const Territory *rows[DOM_MAX_TERRITORIES];
        int count = 0;
        StatusCode status = srch_rank(&engine->reg, &rest, rows, &count);
        if (status != ST_OK) return status;
        printf("RANK count=%d\n", count);
        for (int i = 0; i < count; i++) {
            met_render_rank(i + 1, rows[i], text, sizeof(text));
            printf("%s\n", text);
        }
        return ST_OK;
    }
    if (strcmp(scope, "stats") == 0) {
        if (rest.npairs != 0) return ST_BAD_ARG;
        met_render_stats(&engine->reg, text, sizeof(text));
        printf("%s\n", text);
        return ST_OK;
    }
    return ST_BAD_ARG;
}

int main(void) {
    Engine engine;
    ops_engine_init(&engine);
    char raw[4096], message[2048];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        const char *text = lex_trim(raw);
        if (*text == '\0') continue;
        ParsedLine line;
        StatusCode status = lex_parse_line(text, &line);
        if (status != ST_OK) { print_status(status); continue; }
        if (strcmp(line.verb, "EXIT") == 0 || strcmp(line.verb, "QUIT") == 0) {
            if (line.npairs != 0) { print_status(ST_BAD_ARG); continue; }
            break;
        }
        if (strcmp(line.verb, "INIT") == 0) status = ops_init(&engine, &line, message, sizeof(message));
        else if (strcmp(line.verb, "REGISTER") == 0) status = ops_register(&engine, &line, message, sizeof(message));
        else if (strcmp(line.verb, "UPDATE") == 0) status = ops_update(&engine, &line, message, sizeof(message));
        else if (strcmp(line.verb, "ADVANCE") == 0) status = ops_advance(&engine, &line, message, sizeof(message));
        else if (strcmp(line.verb, "REMOVE") == 0) status = ops_remove(&engine, &line, message, sizeof(message));
        else if (strcmp(line.verb, "ROLLBACK") == 0) status = ops_rollback(&engine, &line, message, sizeof(message));
        else if (strcmp(line.verb, "REPORT") == 0) status = handle_report(&engine, &line);
        else status = ST_CMD;
        if (status == ST_OK) { if (strcmp(line.verb, "REPORT") != 0) printf("%s\n", message); }
        else print_status(status);
    }
    return 0;
}
