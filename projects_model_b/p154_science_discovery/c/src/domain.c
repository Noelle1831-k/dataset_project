#include "common.h"

typedef struct {
    const char *name;
    int weight;
} FieldDef;

static const FieldDef FIELDS[] = {
    {"physics", 5}, {"chemistry", 4}, {"biology", 3}, {"astronomy", 6}, {"geology", 2}
};

bool dom_valid_field(const char *field) {
    for (size_t i = 0; i < sizeof(FIELDS) / sizeof(FIELDS[0]); ++i) {
        if (strcmp(FIELDS[i].name, field) == 0) return true;
    }
    return false;
}

int dom_field_weight(const char *field) {
    for (size_t i = 0; i < sizeof(FIELDS) / sizeof(FIELDS[0]); ++i) {
        if (strcmp(FIELDS[i].name, field) == 0) return FIELDS[i].weight;
    }
    return 0;
}

void dom_make(Entity *entity, const char *id, const char *field, int tier) {
    memset(entity, 0, sizeof(*entity));
    snprintf(entity->id, ID_CAP, "%s", id);
    snprintf(entity->field, FIELD_CAP, "%s", field);
    entity->tier = tier;
    entity->state = DOM_OPEN;
    entity->revision = 1;
    entity->active = 1;
}

const char *dom_state_name(int state) {
    switch (state) {
        case DOM_OPEN: return "OPEN";
        case DOM_ACTIVE: return "ACTIVE";
        case DOM_VERIFIED: return "VERIFIED";
        case DOM_REMOVED: return "REMOVED";
        default: return "UNKNOWN";
    }
}

int dom_state_from_name(const char *name) {
    if (strcmp(name, "OPEN") == 0) return DOM_OPEN;
    if (strcmp(name, "ACTIVE") == 0) return DOM_ACTIVE;
    if (strcmp(name, "VERIFIED") == 0) return DOM_VERIFIED;
    if (strcmp(name, "REMOVED") == 0) return DOM_REMOVED;
    return -1;
}

int dom_state_for_score(int64_t score) {
    if (score >= 2000) return DOM_VERIFIED;
    if (score > 0) return DOM_ACTIVE;
    return DOM_OPEN;
}

int64_t dom_apply_run(Entity *entity, int64_t amount) {
    int64_t gain = amount * (dom_field_weight(entity->field) + entity->tier);
    entity->score += gain;
    entity->samples += amount;
    entity->runs += 1;
    entity->state = dom_state_for_score(entity->score);
    entity->revision += 1;
    return gain;
}
