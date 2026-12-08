#include "common.h"

typedef struct {
    const char *verb;
    const char *keys[6];
    int key_count;
} Allowed;

static const Allowed allowed[] = {
    {"DEFINE", {"id", "sound", "steps", "velocity"}, 4},
    {"PLACE", {"id", "step", "velocity"}, 3},
    {"REMOVE", {"id", "step"}, 2},
    {"CONFIG", {"bpm", "swing", "quantize"}, 3},
    {"FILTER", {"sound", "min_hits", "max_hits", "order", "top"}, 5},
    {"ROLLBACK", {"count"}, 1},
    {"REPORT", {"id", "mode", "metric", "top"}, 4},
    {"EXIT", {NULL}, 0},
    {"QUIT", {NULL}, 0},
};

static StatusCode validate_fields(const Request *request) {
    const Allowed *rule = NULL;
    for (size_t index = 0; index < sizeof(allowed) / sizeof(allowed[0]); ++index) {
        if (strcmp(request->verb, allowed[index].verb) == 0) rule = &allowed[index];
    }
    if (rule == NULL) return ST_BAD_VERB;
    for (int index = 0; index < request->fields.count; ++index) {
        bool found = false;
        for (int key = 0; key < rule->key_count; ++key) {
            if (strcmp(request->fields.items[index].key, rule->keys[key]) == 0) found = true;
        }
        if (!found) return ST_BAD_FIELD;
    }
    return ST_OK;
}

static StatusCode handle_report(OperationEngine *engine, const Fields *fields, Lines *out) {
    static const char *modes[] = {"summary", "leaderboard"};
    static const char *metrics[] = {"hits", "density", "velocity", "energy"};
    const char *mode = NULL;
    lines_reset(out);
    StatusCode status = lex_choice(fields, "mode", modes, 2, "detail", &mode);
    if (status != ST_OK) return status;
    if (strcmp(mode, "detail") == 0) {
        const char *ident = NULL;
        bool present = false;
        status = lex_word(fields, "id", true, &ident, &present);
        if (status != ST_OK) return status;
        if (fields_has(fields, "mode") || fields_has(fields, "metric") ||
            fields_has(fields, "top")) return ST_BAD_FIELD;
        Pattern *pattern = reg_get(engine->repo, ident);
        if (pattern == NULL) return ST_NOT_FOUND;
        char text[LINE_CAP];
        met_inspect(pattern, text, sizeof(text));
        lines_add(out, "%s", text);
        return ST_OK;
    }
    if (fields_has(fields, "id")) return ST_BAD_FIELD;
    if (strcmp(mode, "summary") == 0) {
        char text[LINE_CAP];
        met_summary(engine->repo, engine->config, text, sizeof(text));
        lines_add(out, "%s", text);
        return ST_OK;
    }
    const char *metric = NULL;
    status = lex_choice(fields, "metric", metrics, 4, NULL, &metric);
    if (status != ST_OK) return status;
    int top = 100;
    bool present = false;
    status = lex_int(fields, "top", 1, 100, false, &top, &present);
    if (status != ST_OK) return status;
    if (!present) top = 100;
    PatternList list;
    reg_all(engine->repo, &list);
    srch_rank(&list, metric, engine->config);
    srch_top(&list, top);
    met_leaderboard(&list, metric, engine->config, out);
    return ST_OK;
}

static StatusCode handle_filter(OperationEngine *engine, const Fields *fields, Lines *out) {
    PatternList list;
    lines_reset(out);
    StatusCode status = srch_filter(engine->repo, fields, engine->config, &list);
    if (status != ST_OK) return status;
    if (list.count == 0) {
        lines_add(out, "NONE");
        return ST_OK;
    }
    for (int index = 0; index < list.count; ++index) {
        char row[LINE_CAP];
        srch_render_row(list.items[index], engine->config, row, sizeof(row));
        lines_add(out, "%s", row);
    }
    return ST_OK;
}

int main(void) {
    Registry repo;
    Config config = {120, 50, 4};
    Journal journal;
    OperationEngine engine;
    reg_init(&repo);
    jrn_init(&journal);
    jrn_start(&journal, &repo, &config);
    ops_init(&engine, &repo, &config, &journal);
    char raw[1024];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        Request request;
        int blank = 0;
        StatusCode status = lex_parse_line(raw, &request, &blank);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        if (blank) continue;
        status = validate_fields(&request);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        if (strcmp(request.verb, "EXIT") == 0 || strcmp(request.verb, "QUIT") == 0) break;
        Lines out;
        out.count = 0;
        if (strcmp(request.verb, "FILTER") == 0) {
            status = handle_filter(&engine, &request.fields, &out);
        } else if (strcmp(request.verb, "REPORT") == 0) {
            status = handle_report(&engine, &request.fields, &out);
        } else if (strcmp(request.verb, "CONFIG") == 0) {
            status = ops_config(&engine, &request.fields, &out);
        } else if (strcmp(request.verb, "DEFINE") == 0) {
            status = ops_define(&engine, &request.fields, &out);
        } else if (strcmp(request.verb, "PLACE") == 0) {
            status = ops_place(&engine, &request.fields, &out);
        } else if (strcmp(request.verb, "REMOVE") == 0) {
            status = ops_remove(&engine, &request.fields, &out);
        } else {
            status = ops_rollback(&engine, &request.fields, &out);
        }
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        for (int index = 0; index < out.count; ++index) printf("%s\n", out.text[index]);
        fflush(stdout);
    }
    jrn_free(&journal);
    return 0;
}
