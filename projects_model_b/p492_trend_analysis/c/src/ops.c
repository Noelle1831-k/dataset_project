#include "common.h"

static const char *TRACK_ALLOWED[] = {
    "id", "topic", "category", "sentiment", "reach", "engagement"
};
static const char *UPDATE_ALLOWED[] = {
    "id", "topic", "category", "sentiment", "reach", "engagement"
};
static const char *REMOVE_ALLOWED[] = {"id"};
static const char *ROLLBACK_ALLOWED[] = {"steps"};

void ops_init(OperationEngine *engine, Registry *registry, Journal *journal) {
    engine->registry = registry;
    engine->journal = journal;
}

StatusCode ops_track(OperationEngine *engine, const Tokens *tokens, int start) {
    Pairs pairs;
    StatusCode status = lex_parse_pairs(tokens, start, TRACK_ALLOWED, 6, &pairs);
    if (status != ST_OK) {
        return status;
    }
    Entity entity;
    status = dom_build(&pairs, &entity);
    if (status != ST_OK) {
        return status;
    }
    status = reg_add(engine->registry, &entity);
    if (status != ST_OK) {
        return status;
    }
    jrn_record_add(engine->journal, entity.id);
    printf("OK TRACKED id=%s score=%" PRId64 "\n", entity.id, dom_score(&entity));
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Tokens *tokens, int start) {
    Pairs pairs;
    StatusCode status = lex_parse_pairs(tokens, start, UPDATE_ALLOWED, 6, &pairs);
    if (status != ST_OK) {
        return status;
    }
    const char *id = pairs_get(&pairs, "id");
    if (id == NULL || pairs.count == 1) {
        return ST_BAD_ARG;
    }
    Entity *found = reg_find(engine->registry, id);
    if (found == NULL) {
        return ST_NOT_FOUND;
    }
    const Entity current = *found;
    Entity revised;
    status = dom_change(&current, &pairs, &revised);
    if (status != ST_OK) {
        return status;
    }
    jrn_record_before(engine->journal, &current);
    reg_put(engine->registry, &revised);
    printf("OK UPDATED id=%s score=%" PRId64 "\n", revised.id, dom_score(&revised));
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Tokens *tokens, int start) {
    Pairs pairs;
    StatusCode status = lex_parse_pairs(tokens, start, REMOVE_ALLOWED, 1, &pairs);
    if (status != ST_OK) {
        return status;
    }
    const char *id = pairs_get(&pairs, "id");
    if (id == NULL) {
        return ST_BAD_ARG;
    }
    Entity removed;
    if (!reg_remove(engine->registry, id, &removed)) {
        return ST_NOT_FOUND;
    }
    jrn_record_before(engine->journal, &removed);
    printf("OK REMOVED id=%s\n", removed.id);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Tokens *tokens, int start) {
    Pairs pairs;
    StatusCode status = lex_parse_pairs(tokens, start, ROLLBACK_ALLOWED, 1, &pairs);
    if (status != ST_OK) {
        return status;
    }
    int64_t steps = 1;
    const char *text = pairs_get(&pairs, "steps");
    if (text != NULL) {
        status = lex_parse_int(text, 1, 50, &steps);
        if (status != ST_OK) {
            return status;
        }
    }
    if (jrn_size(engine->journal) == 0) {
        return ST_EMPTY;
    }
    const int64_t applied = jrn_rollback(engine->registry, engine->journal, steps);
    printf("OK ROLLBACK applied=%" PRId64 " size=%d\n", applied,
           reg_count(engine->registry));
    return ST_OK;
}
