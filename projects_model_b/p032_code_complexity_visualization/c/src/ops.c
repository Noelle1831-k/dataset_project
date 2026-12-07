#include "common.h"

static StatusCode ops_register(Engine *engine, const ParsedLine *line) {
    const char *allowed[] = {"id", "lang", "loc", "cyclo", "depth", "dup"};
    char lang[5];
    MetricUpdate values;
    Snippet snippet;
    StatusCode status;
    status = lex_ensure_keys(line, allowed, 6, allowed, 6);
    if (status != ST_OK) return status;
    if (!dom_valid_id(lex_find(line, "id"))) return ST_BAD_ARG;
    status = lex_parse_choice(lex_find(line, "lang"),
                              (const char *const[]){"c", "cpp", "js", "py"}, 4,
                              lang, sizeof(lang));
    if (status != ST_OK) return status;
    status = lex_parse_metrics(line, &values, false);
    if (status != ST_OK) return status;
    if (values.dup > values.loc) return ST_BAD_ARG;
    if (reg_contains(&engine->registry, lex_find(line, "id"))) return ST_DUP_ID;
    status = dom_build(lex_find(line, "id"), lang, values.loc, values.cyclo,
                       values.depth, values.dup,
                       reg_next_seq(&engine->registry), &snippet);
    if (status != ST_OK) return status;
    status = reg_put(&engine->registry, &snippet);
    if (status != ST_OK) return status;
    status = jrn_record(&engine->journal, "register", snippet.id, NULL);
    if (status != ST_OK) return status;
    printf("OK REGISTER id=%s risk=%" PRId64 " grade=%s\n",
           snippet.id, snippet.risk, snippet.grade);
    return ST_OK;
}

static StatusCode ops_update(Engine *engine, const ParsedLine *line) {
    const char *allowed[] = {"id", "loc", "cyclo", "depth", "dup"};
    const char *required[] = {"id"};
    Snippet *current;
    Snippet before;
    Snippet revised;
    MetricUpdate changes;
    StatusCode status;
    status = lex_ensure_keys(line, allowed, 5, required, 1);
    if (status != ST_OK) return status;
    if (!dom_valid_id(lex_find(line, "id"))) return ST_BAD_ARG;
    current = reg_find(&engine->registry, lex_find(line, "id"));
    if (current == NULL) return ST_NOT_FOUND;
    status = lex_parse_metrics(line, &changes, true);
    if (status != ST_OK) return status;
    int64_t merged_loc = changes.has_loc ? changes.loc : current->loc;
    int64_t merged_dup = changes.has_dup ? changes.dup : current->dup;
    if (merged_dup > merged_loc) return ST_BAD_ARG;
    before = *current;
    status = dom_revised(&before, &changes, &revised);
    if (status != ST_OK) return status;
    status = reg_put(&engine->registry, &revised);
    if (status != ST_OK) return status;
    status = jrn_record(&engine->journal, "update", revised.id, &before);
    if (status != ST_OK) return status;
    printf("OK UPDATE id=%s risk=%" PRId64 " grade=%s\n",
           revised.id, revised.risk, revised.grade);
    return ST_OK;
}

static StatusCode ops_remove(Engine *engine, const ParsedLine *line) {
    const char *allowed[] = {"id"};
    Snippet before;
    StatusCode status;
    status = lex_ensure_keys(line, allowed, 1, allowed, 1);
    if (status != ST_OK) return status;
    if (!dom_valid_id(lex_find(line, "id"))) return ST_BAD_ARG;
    if (!reg_remove(&engine->registry, lex_find(line, "id"), &before)) {
        return ST_NOT_FOUND;
    }
    status = jrn_record(&engine->journal, "remove", before.id, &before);
    if (status != ST_OK) return status;
    printf("OK REMOVE id=%s\n", before.id);
    return ST_OK;
}

static StatusCode ops_rollback(Engine *engine, const ParsedLine *line) {
    const char *allowed[] = {"steps"};
    int64_t requested = 1;
    StatusCode status;
    status = lex_ensure_keys(line, allowed, 1, NULL, 0);
    if (status != ST_OK) return status;
    const char *value = lex_find(line, "steps");
    if (value != NULL) {
        status = lex_parse_uint(value, 1, 1000, &requested);
        if (status != ST_OK) return status;
    }
    if (jrn_depth(&engine->journal) == 0) return ST_EMPTY;
    int reverted = jrn_rollback(&engine->journal, &engine->registry, (int)requested);
    printf("OK ROLLBACK reverted=%d remaining=%d\n", reverted,
           jrn_depth(&engine->journal));
    return ST_OK;
}

static StatusCode ops_filter(Engine *engine, const ParsedLine *line) {
    static Snippet source[MAX_SNIPPETS];
    static Snippet chosen[MAX_SNIPPETS];
    FilterSpec spec;
    StatusCode status = srch_build_filter(line, &spec);
    if (status != ST_OK) return status;
    int count = reg_all(&engine->registry, source, MAX_SNIPPETS);
    int selected = srch_filter(source, count, &spec, chosen, MAX_SNIPPETS);
    met_emit_filter(chosen, selected);
    return ST_OK;
}

static StatusCode ops_leaderboard(Engine *engine, const ParsedLine *line) {
    static Snippet source[MAX_SNIPPETS];
    static Snippet chosen[MAX_SNIPPETS];
    LeaderSpec spec;
    StatusCode status = srch_build_leader(line, &spec);
    if (status != ST_OK) return status;
    int count = reg_all(&engine->registry, source, MAX_SNIPPETS);
    int selected = srch_rank(source, count, &spec, chosen, MAX_SNIPPETS);
    met_emit_leaderboard(chosen, selected, &spec);
    return ST_OK;
}

static StatusCode ops_report(Engine *engine, const ParsedLine *line) {
    static Snippet items[MAX_SNIPPETS];
    StatusCode status = lex_ensure_keys(line, NULL, 0, NULL, 0);
    if (status != ST_OK) return status;
    int count = reg_all(&engine->registry, items, MAX_SNIPPETS);
    met_emit_report(items, count);
    return ST_OK;
}

StatusCode ops_execute(Engine *engine, const ParsedLine *line) {
    if (strcmp(line->command, "REGISTER") == 0) {
        return ops_register(engine, line);
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        return ops_update(engine, line);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        return ops_remove(engine, line);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, line);
    }
    if (strcmp(line->command, "FILTER") == 0) {
        return ops_filter(engine, line);
    }
    if (strcmp(line->command, "LEADERBOARD") == 0) {
        return ops_leaderboard(engine, line);
    }
    if (strcmp(line->command, "REPORT") == 0) {
        return ops_report(engine, line);
    }
    return ST_CMD;
}
