#include "common.h"

Planet dom_make_planet(const char *id, PlanetKind kind, int resource,
                       int danger, int civ) {
    Planet planet;
    memset(&planet, 0, sizeof(planet));
    strncpy(planet.id, id, MAX_ID - 1);
    planet.kind = kind;
    planet.resource = resource;
    planet.danger = danger;
    planet.civ = civ;
    planet.fleet = 6;
    if (kind == KIND_GAS) {
        planet.fleet = 8;
    } else if (kind == KIND_ICE) {
        planet.fleet = 4;
    }
    planet.tech = 1;
    return planet;
}

int dom_score(const Planet *planet) {
    int64_t score = 100 + 3LL * planet->resource + 2LL * planet->civ
        - 2LL * planet->danger + 4LL * planet->fleet + 6LL * planet->tech;
    return (int)score;
}

const char *dom_status(const Planet *planet) {
    if (planet->danger >= 70) {
        return "HAZARD";
    }
    if (planet->resource >= 60 && planet->civ >= 50) {
        return "THRIVING";
    }
    if (planet->resource < 20 || planet->civ < 20) {
        return "FRAGILE";
    }
    return "STABLE";
}

int dom_field_value(const Planet *planet, FieldId field) {
    switch (field) {
        case FLD_SCORE: return dom_score(planet);
        case FLD_RESOURCE: return planet->resource;
        case FLD_DANGER: return planet->danger;
        case FLD_CIV: return planet->civ;
        case FLD_FLEET: return planet->fleet;
        default: return planet->tech;
    }
}

void dom_bounds(FieldId field, int *low, int *high) {
    *low = 0;
    *high = field == FLD_TECH ? 20 : 100;
}

bool dom_assign(Planet *planet, FieldId field, int value) {
    if (field == FLD_SCORE) {
        return false;
    }
    if (field == FLD_RESOURCE) {
        planet->resource = value;
    } else if (field == FLD_DANGER) {
        planet->danger = value;
    } else if (field == FLD_CIV) {
        planet->civ = value;
    } else if (field == FLD_FLEET) {
        planet->fleet = value;
    } else {
        planet->tech = value;
    }
    return true;
}

bool dom_upgrade(const Planet *planet, FieldId field, int amount, int *proposed) {
    int low = 0;
    int high = 0;
    if (field == FLD_SCORE) {
        return false;
    }
    dom_bounds(field, &low, &high);
    *proposed = dom_field_value(planet, field) + amount;
    return *proposed >= low && *proposed <= high;
}
