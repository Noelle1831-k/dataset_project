#include "common.h"

StatusCode ops_add(OperationEngine *engine, const ParseResult *request, DomTask *added) {
    DomTask task;
    StatusCode code = dom_build_task(request, &task);
    int i;
    if (code != ST_OK) {
        return code;
    }
    for (i = 0; i < task.ndeps; ++i) {
        if (reg_missing_dep(engine->reg, task.deps[i])) {
            return ST_NOT_FOUND;
        }
    }
    if (reg_creates_cycle(engine->reg, task.id, task.deps, task.ndeps)) {
        return ST_CYCLE;
    }
    code = reg_insert(engine->reg, &task);
    if (code == ST_OK) {
        *added = dom_clone(&task);
    }
    return code;
}

StatusCode ops_update(OperationEngine *engine, const ParseResult *request, DomTask *updated) {
    const char *id_text = parse_value(request, "id");
    char id[MAX_ID + 1];
    DomTask current;
    DomTask candidate;
    StatusCode code;
    int index;
    int i;
    if (id_text == NULL || !lex_decode_id(id_text, id)) {
        return ST_BAD_ARG;
    }
    index = reg_find(engine->reg, id);
    if (index < 0) {
        return ST_NOT_FOUND;
    }
    current = dom_clone(&engine->reg->tasks[index]);
    code = dom_apply_update(&current, request, &candidate);
    if (code != ST_OK) {
        return code;
    }
    for (i = 0; i < candidate.ndeps; ++i) {
        if (reg_missing_dep(engine->reg, candidate.deps[i])) {
            return ST_NOT_FOUND;
        }
    }
    if (reg_creates_cycle(engine->reg, id, candidate.deps, candidate.ndeps)) {
        return ST_CYCLE;
    }
    code = reg_replace(engine->reg, &candidate);
    if (code == ST_OK) {
        *updated = dom_clone(&candidate);
    }
    return code;
}

StatusCode ops_remove(OperationEngine *engine, const ParseResult *request,
                      DomTask *removed, int *detached) {
    const char *id_text;
    char id[MAX_ID + 1];
    if (request->nvalues != 1 || strcmp(request->keys[0], "id") != 0) {
        return ST_BAD_ARG;
    }
    id_text = request->vals[0];
    if (!lex_decode_id(id_text, id)) {
        return ST_BAD_ARG;
    }
    return reg_remove(engine->reg, id, removed, detached);
}

StatusCode ops_schedule(OperationEngine *engine, Plan *plan) {
    return srch_plan(engine->reg, plan);
}

StatusCode ops_filter(OperationEngine *engine, const ParseResult *request,
                      char ids[MAX_TASKS][MAX_ID + 1], int *nids) {
    return srch_filter(engine->reg, request, ids, nids);
}

StatusCode ops_report(OperationEngine *engine, int version, char *out, size_t cap) {
    Plan plan;
    StatusCode code = srch_plan(engine->reg, &plan);
    if (code != ST_OK) {
        return code;
    }
    met_report(engine->reg, &plan, version, out, cap);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, Journal *journal, int target, int *new_version) {
    StatusCode code = jrn_restore(journal, target, engine->reg);
    if (code != ST_OK) {
        return code;
    }
    code = jrn_record(journal, engine->reg);
    if (code == ST_OK) {
        *new_version = jrn_version(journal);
    }
    return code;
}
