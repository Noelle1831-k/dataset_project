#include "common.h"

StatusCode ops_register(Registry *registry, const char *id, const char *field, int tier,
                        char *line, size_t cap) {
    Entity entity;
    if (reg_find(registry, id) != NULL) return ST_DUP;
    dom_make(&entity, id, field, tier);
    if (!reg_add(registry, &entity)) return ST_LIMIT;
    snprintf(line, cap, "OK REGISTER %s", id);
    return ST_OK;
}

StatusCode ops_run(Registry *registry, Journal *journal, const char *id, int64_t samples,
                   char *line, size_t cap) {
    Entity *entity = reg_find(registry, id);
    if (entity == NULL) return ST_NOT_FOUND;
    if (entity->state == DOM_REMOVED || entity->state == DOM_VERIFIED) return ST_STATE;
    if (entity->runs >= 20 || entity->samples + samples > 3000) return ST_LIMIT;
    if (!jrn_record(journal, registry, entity)) return ST_LIMIT;
    int64_t gain = dom_apply_run(entity, samples);
    snprintf(line, cap, "OK RUN %s gain=%" PRId64 " score=%" PRId64 " status=%s",
             id, gain, entity->score, dom_state_name(entity->state));
    return ST_OK;
}

StatusCode ops_update(Registry *registry, Journal *journal, const char *id, int tier,
                      char *line, size_t cap) {
    Entity *entity = reg_find(registry, id);
    if (entity == NULL) return ST_NOT_FOUND;
    if (entity->state == DOM_REMOVED || entity->state == DOM_VERIFIED) return ST_STATE;
    if (entity->tier == tier) return ST_NOOP;
    if (!jrn_record(journal, registry, entity)) return ST_LIMIT;
    entity->tier = tier;
    entity->revision += 1;
    snprintf(line, cap, "OK UPDATE %s tier=%d rev=%d", id, tier, entity->revision);
    return ST_OK;
}

StatusCode ops_remove(Registry *registry, Journal *journal, const char *id,
                      char *line, size_t cap) {
    Entity *entity = reg_find(registry, id);
    if (entity == NULL) return ST_NOT_FOUND;
    if (entity->state == DOM_REMOVED) return ST_STATE;
    if (!jrn_record(journal, registry, entity)) return ST_LIMIT;
    entity->state = DOM_REMOVED;
    entity->revision += 1;
    snprintf(line, cap, "OK REMOVE %s rev=%d", id, entity->revision);
    return ST_OK;
}

StatusCode ops_rollback(Registry *registry, Journal *journal, const char *id,
                        char *line, size_t cap) {
    Entity restored;
    if (reg_find(registry, id) == NULL) return ST_NOT_FOUND;
    if (!jrn_restore(journal, registry, id, &restored)) return ST_EMPTY;
    reg_put(registry, &restored);
    snprintf(line, cap, "OK ROLLBACK %s rev=%d status=%s",
             id, restored.revision, dom_state_name(restored.state));
    return ST_OK;
}
