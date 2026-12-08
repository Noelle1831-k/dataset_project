#include "common.h"

static const char *const CREATE_ALLOWED[] = {"id", "root", "scale", "tempo"};
static const char *const CREATE_REQUIRED[] = {"id", "root", "scale"};
static const char *const TRANSPOSE_ALLOWED[] = {"id", "by"};
static const char *const TRANSPOSE_REQUIRED[] = {"id", "by"};
static const char *const REMOVE_ALLOWED[] = {"id"};
static const char *const REMOVE_REQUIRED[] = {"id"};
static const char *const ROLLBACK_ALLOWED[] = {"steps"};
static const char *const ROLLBACK_REQUIRED[] = {"steps"};

static void reset_result(OpsResult *result, const char *action) {
    memset(result, 0, sizeof(*result));
    result->action = action;
}

StatusCode ops_create(OperationEngine *engine, const ParsedLine *line, OpsResult *result) {
    StatusCode status = lex_require_keys(line, CREATE_ALLOWED, 4, CREATE_REQUIRED, 3);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_ID + 1];
    status = lex_id_arg(line, "id", id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    const char *root_token = NULL;
    status = lex_text_arg(line, "root", &root_token);
    if (status != ST_OK) {
        return status;
    }
    int root = 0;
    status = dom_parse_root(root_token, &root);
    if (status != ST_OK) {
        return status;
    }
    char scale[MAX_SCALE_NAME + 1];
    status = lex_lower_arg(line, "scale", scale, sizeof(scale));
    if (status != ST_OK) {
        return status;
    }
    int tempo = 0;
    status = lex_bounded_int_or(line, "tempo", 40, 240, 100, &tempo);
    if (status != ST_OK) {
        return status;
    }
    ScaleEntity entity;
    status = dom_build(id, root, scale, tempo, &entity);
    if (status != ST_OK) {
        return status;
    }
    if (reg_get(engine->registry, id) != NULL) {
        return ST_DUPLICATE;
    }
    status = jrn_record(engine->journal, engine->registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(engine->registry, &entity);
    if (status != ST_OK) {
        return status;
    }
    reset_result(result, "CREATED");
    result->entity = entity;
    return ST_OK;
}

StatusCode ops_transpose(OperationEngine *engine, const ParsedLine *line, OpsResult *result) {
    StatusCode status = lex_require_keys(line, TRANSPOSE_ALLOWED, 2, TRANSPOSE_REQUIRED, 2);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_ID + 1];
    status = lex_id_arg(line, "id", id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    int semitones = 0;
    status = lex_bounded_int(line, "by", -24, 24, &semitones);
    if (status != ST_OK) {
        return status;
    }
    ScaleEntity prior;
    status = reg_require(engine->registry, id, &prior);
    if (status != ST_OK) {
        return status;
    }
    ScaleEntity shifted;
    status = dom_transpose(&prior, semitones, &shifted);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->journal, engine->registry);
    if (status != ST_OK) {
        return status;
    }
    status = reg_replace(engine->registry, &shifted);
    if (status != ST_OK) {
        return status;
    }
    reset_result(result, "TRANSPOSED");
    result->entity = shifted;
    result->by = semitones;
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const ParsedLine *line, OpsResult *result) {
    StatusCode status = lex_require_keys(line, REMOVE_ALLOWED, 1, REMOVE_REQUIRED, 1);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_ID + 1];
    status = lex_id_arg(line, "id", id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    ScaleEntity prior;
    status = reg_require(engine->registry, id, &prior);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->journal, engine->registry);
    if (status != ST_OK) {
        return status;
    }
    ScaleEntity removed;
    status = reg_remove(engine->registry, id, &removed);
    if (status != ST_OK) {
        return status;
    }
    reset_result(result, "REMOVED");
    result->entity = prior;
    result->remaining = reg_count(engine->registry);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const ParsedLine *line, OpsResult *result) {
    StatusCode status = lex_require_keys(line, ROLLBACK_ALLOWED, 1, ROLLBACK_REQUIRED, 1);
    if (status != ST_OK) {
        return status;
    }
    int steps = 0;
    status = lex_bounded_int(line, "steps", 0, 1000, &steps);
    if (status != ST_OK) {
        return status;
    }
    status = jrn_peek(engine->journal, steps);
    if (status != ST_OK) {
        return status;
    }
    for (int index = 0; index < steps; index++) {
        Snapshot snapshot;
        status = jrn_pop(engine->journal, &snapshot);
        if (status != ST_OK) {
            return status;
        }
        reg_restore(engine->registry, &snapshot);
        reg_free_snapshot(&snapshot);
    }
    reset_result(result, "ROLLBACK");
    result->steps = steps;
    result->entity_count = reg_count(engine->registry);
    return ST_OK;
}
