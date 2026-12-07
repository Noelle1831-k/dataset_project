#include "common.h"

static const char *KINDS[] = {"star", "planet", "moon", "dwarf", "comet"};
static const char *FIELDS[] = {"name", "kind", "parent", "orbit_km", "radius_km", "period_days"};

bool dom_id_valid(const char *text) {
    if (text == NULL || text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!((*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || *p == '_')) {
            return false;
        }
    }
    return true;
}

bool dom_name_valid(const char *text) {
    if (text == NULL || *text == '\0' || strlen(text) > 24) {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        bool okay = (*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z')
            || (*p >= '0' && *p <= '9') || *p == '_' || *p == '.' || *p == '-';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool dom_kind_valid(const char *kind) {
    for (size_t i = 0; i < sizeof(KINDS) / sizeof(KINDS[0]); ++i) {
        if (strcmp(kind, KINDS[i]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode dom_make_entity(const Args *args, int seq, Entity *out) {
    const char *id = NULL;
    const char *name = NULL;
    const char *kind = NULL;
    const char *parent = NULL;
    const char *orbit = NULL;
    const char *radius = NULL;
    const char *period = NULL;
    if (lex_require(args, "id", &id) != ST_OK || !dom_id_valid(id)) {
        return ST_BAD_ARG;
    }
    if (lex_require(args, "name", &name) != ST_OK || !dom_name_valid(name)) {
        return ST_BAD_ARG;
    }
    if (lex_require(args, "kind", &kind) != ST_OK || !dom_kind_valid(kind)) {
        return ST_BAD_ARG;
    }
    if (lex_require(args, "parent", &parent) != ST_OK
        || (strcmp(parent, "-") != 0 && !dom_id_valid(parent))) {
        return ST_BAD_ARG;
    }
    if (lex_require(args, "orbit_km", &orbit) != ST_OK
        || lex_require(args, "radius_km", &radius) != ST_OK
        || lex_require(args, "period_days", &period) != ST_OK) {
        return ST_BAD_ARG;
    }
    int64_t orbit_value = 0;
    int64_t radius_value = 0;
    int64_t period_value = 0;
    if (lex_parse_i64(orbit, 0, INT64_C(10000000000), &orbit_value) != ST_OK
        || lex_parse_i64(radius, 1, 10000000, &radius_value) != ST_OK
        || lex_parse_i64(period, 0, 1000000, &period_value) != ST_OK) {
        return ST_BAD_ARG;
    }
    memset(out, 0, sizeof(*out));
    snprintf(out->id, MAX_ID, "%s", id);
    snprintf(out->name, MAX_NAME, "%s", name);
    snprintf(out->kind, MAX_KIND, "%s", kind);
    snprintf(out->parent, MAX_PARENT, "%s", parent);
    out->orbit_km = orbit_value;
    out->radius_km = radius_value;
    out->period_days = period_value;
    out->seq = seq;
    return dom_check_invariants(out);
}

StatusCode dom_check_invariants(const Entity *entity) {
    if (!dom_id_valid(entity->id) || !dom_name_valid(entity->name)
        || !dom_kind_valid(entity->kind)) {
        return ST_BAD_ARG;
    }
    if (strcmp(entity->kind, "star") == 0 && strcmp(entity->parent, "-") != 0) {
        return ST_CONSTRAINT;
    }
    if (strcmp(entity->kind, "star") != 0 && strcmp(entity->parent, "-") == 0) {
        return ST_CONSTRAINT;
    }
    if (entity->radius_km < 1 || entity->orbit_km < 0 || entity->period_days < 0) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode dom_apply_field(Entity *entity, const char *field, const char *value) {
    bool mutable_field = false;
    for (size_t i = 0; i < sizeof(FIELDS) / sizeof(FIELDS[0]); ++i) {
        if (strcmp(field, FIELDS[i]) == 0) {
            mutable_field = true;
        }
    }
    if (!mutable_field) {
        return ST_BAD_ARG;
    }
    if (strcmp(field, "name") == 0) {
        if (!dom_name_valid(value)) {
            return ST_BAD_ARG;
        }
        snprintf(entity->name, MAX_NAME, "%s", value);
    } else if (strcmp(field, "kind") == 0) {
        if (!dom_kind_valid(value)) {
            return ST_BAD_ARG;
        }
        snprintf(entity->kind, MAX_KIND, "%s", value);
    } else if (strcmp(field, "parent") == 0) {
        if (strcmp(value, "-") != 0 && !dom_id_valid(value)) {
            return ST_BAD_ARG;
        }
        snprintf(entity->parent, MAX_PARENT, "%s", value);
    } else if (strcmp(field, "orbit_km") == 0 || strcmp(field, "radius_km") == 0
               || strcmp(field, "period_days") == 0) {
        int64_t low = 0;
        int64_t high = INT64_C(10000000000);
        if (strcmp(field, "radius_km") == 0) {
            low = 1;
            high = 10000000;
        } else if (strcmp(field, "period_days") == 0) {
            high = 1000000;
        }
        int64_t parsed = 0;
        if (lex_parse_i64(value, low, high, &parsed) != ST_OK) {
            return ST_BAD_ARG;
        }
        if (strcmp(field, "orbit_km") == 0) {
            entity->orbit_km = parsed;
        } else if (strcmp(field, "radius_km") == 0) {
            entity->radius_km = parsed;
        } else {
            entity->period_days = parsed;
        }
    }
    return dom_check_invariants(entity);
}

StatusCode dom_metric_value(const Entity *entity, const char *metric, int64_t *out) {
    if (strcmp(metric, "radius") == 0) {
        *out = entity->radius_km;
    } else if (strcmp(metric, "orbit") == 0) {
        *out = entity->orbit_km;
    } else if (strcmp(metric, "period") == 0) {
        *out = entity->period_days;
    } else {
        return ST_BAD_ARG;
    }
    return ST_OK;
}
