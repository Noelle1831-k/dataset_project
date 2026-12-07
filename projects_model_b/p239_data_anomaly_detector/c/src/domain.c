#include "common.h"

Entity dom_make(const char *id, const char *name, int64_t baseline, int64_t threshold) {
    Entity entity;
    memset(&entity, 0, sizeof(entity));
    strncpy(entity.id, id, MAX_ID);
    entity.id[MAX_ID] = '\0';
    strncpy(entity.name, name, MAX_NAME);
    entity.name[MAX_NAME] = '\0';
    entity.baseline = baseline;
    entity.threshold = threshold;
    entity.revision = 0;
    entity.npoints = 0;
    return entity;
}

bool dom_add_point(Entity *entity, int64_t value) {
    if (entity->npoints >= MAX_POINTS) return false;
    entity->points[entity->npoints] = value;
    entity->npoints += 1;
    entity->revision += 1;
    return true;
}

int64_t dom_deviation(const Entity *entity, int64_t value) {
    int64_t gap = value - entity->baseline;
    return gap < 0 ? -gap : gap;
}

int dom_anomaly_count(const Entity *entity) {
    int total = 0;
    for (int i = 0; i < entity->npoints; ++i) {
        if (dom_deviation(entity, entity->points[i]) > entity->threshold) total += 1;
    }
    return total;
}

Entity dom_clone(const Entity *entity) {
    Entity copy = *entity;
    return copy;
}

const char *dom_status(const Entity *entity) {
    return dom_anomaly_count(entity) > 0 ? "FLAGGED" : "CLEAN";
}
