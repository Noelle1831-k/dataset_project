#include "common.h"

void ops_init(OperationEngine *engine) {
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

StatusCode ops_register(OperationEngine *engine, const char *ident, const char *lang,
                        int indent, const char *code, Document *out) {
    if (reg_find(&engine->registry, ident) != NULL) {
        return ST_EXISTS;
    }
    StatusCode status = dom_build(ident, lang, indent, code, out);
    if (status != ST_OK) {
        return ST_BAD_ARG;
    }
    status = reg_add(&engine->registry, out);
    if (status != ST_OK) {
        return status;
    }
    jrn_forget(&engine->journal, ident);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const char *ident,
                      const char *code, const int *indent, Document *out) {
    Document *current = reg_find(&engine->registry, ident);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    StatusCode status = dom_update(current, code, indent, out);
    if (status != ST_OK) {
        return ST_BAD_ARG;
    }
    jrn_record(&engine->journal, current);
    return reg_put(&engine->registry, out);
}

StatusCode ops_format(OperationEngine *engine, const char *ident,
                      Document *out, FormatResult *result) {
    Document *current = reg_find(&engine->registry, ident);
    if (current == NULL) {
        return ST_NOT_FOUND;
    }
    StatusCode status = met_format(current->code, current->indent, result);
    if (status != ST_OK) {
        return status;
    }
    dom_clone(current, out);
    out->lines = result->count;
    out->depth = result->depth;
    out->score = result->score;
    strncpy(out->status, "FORMATTED", sizeof(out->status) - 1);
    out->status[sizeof(out->status) - 1] = '\0';
    strncpy(out->grade, dom_classify(out->score), sizeof(out->grade) - 1);
    out->grade[sizeof(out->grade) - 1] = '\0';
    out->revision += 1;
    jrn_record(&engine->journal, current);
    status = reg_put(&engine->registry, out);
    return status;
}

StatusCode ops_remove(OperationEngine *engine, const char *ident, Document *out) {
    StatusCode status = reg_remove(&engine->registry, ident, out);
    if (status != ST_OK) {
        return status;
    }
    jrn_record(&engine->journal, out);
    out->revision += 1;
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const char *ident,
                        int steps, Document *out) {
    StatusCode status = jrn_rewind(&engine->journal, ident, steps, out);
    if (status != ST_OK) {
        return status;
    }
    Document *current = reg_find(&engine->registry, ident);
    out->revision = current == NULL ? out->revision + 1 : current->revision + 1;
    return reg_put(&engine->registry, out);
}

StatusCode ops_leaderboard(OperationEngine *engine, int limit, const char *lang,
                           const char *grade) {
    Document selected[MAX_DOCS];
    GradeStats stats;
    int total = reg_snapshot(&engine->registry, selected, MAX_DOCS);
    int count = srch_select(selected, total, lang, grade, selected, MAX_DOCS);
    met_summarize(selected, count, &stats);
    srch_rank(selected, count);
    count = srch_top(selected, count, limit);
    met_render_leaderboard(selected, count, &stats);
    return ST_OK;
}
