#include "common.h"

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

StatusCode ops_register(OperationEngine *engine, const Command *command, Outcome *out) {
    Entity entry;
    StatusCode status = dom_build(command, &entry);
    char line[QL_LINE];
    if (status != ST_OK) return status;
    status = reg_add(engine->registry, &entry);
    if (status != ST_OK) return status;
    if (!jrn_record(engine->journal, NULL, &entry)) return ST_BAD_ARG;
    snprintf(line, sizeof(line), "OK REGISTER id=%s score=%" PRId64 " total=%zu",
             entry.id, dom_score(&entry), reg_size(engine->registry));
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Command *command, Outcome *out) {
    char id[QL_MAX_ID + 1];
    Entity before;
    Entity after;
    Entity *found = NULL;
    StatusCode status = lex_name(command, "id", QL_MAX_ID, true, id);
    char line[QL_LINE];
    if (status != ST_OK) return status;
    found = reg_find(engine->registry, id);
    if (found == NULL) return ST_NOT_FOUND;
    before = *found;
    status = dom_merge(&before, command, &after);
    if (status != ST_OK) return status;
    if (!reg_replace(engine->registry, &after)) return ST_NOT_FOUND;
    if (!jrn_record(engine->journal, &before, &after)) return ST_BAD_ARG;
    snprintf(line, sizeof(line), "OK UPDATE id=%s score=%" PRId64 " total=%zu",
             after.id, dom_score(&after), reg_size(engine->registry));
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Command *command, Outcome *out) {
    char id[QL_MAX_ID + 1];
    Entity removed;
    StatusCode status = lex_name(command, "id", QL_MAX_ID, true, id);
    char line[QL_LINE];
    if (status != ST_OK) return status;
    if (!reg_remove(engine->registry, id, &removed)) return ST_NOT_FOUND;
    if (!jrn_record(engine->journal, &removed, NULL)) return ST_BAD_ARG;
    snprintf(line, sizeof(line), "OK REMOVE id=%s total=%zu",
             id, reg_size(engine->registry));
    out_push(out, line);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Command *command, Outcome *out) {
    int steps = 1;
    char ids_text[QL_IDS_TEXT];
    char line[QL_LINE];
    int reverted = 0;
    StatusCode status = lex_int(command, "steps", 1, 100, false, 1, &steps);
    if (status != ST_OK) return status;
    if (jrn_empty(engine->journal)) return ST_EMPTY;
    reverted = jrn_undo(engine->journal, engine->registry, steps,
                        ids_text, sizeof(ids_text));
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%d total=%zu ids=%s",
             reverted, reg_size(engine->registry), ids_text);
    out_push(out, line);
    return ST_OK;
}
