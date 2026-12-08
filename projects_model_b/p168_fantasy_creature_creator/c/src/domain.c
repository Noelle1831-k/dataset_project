#include "common.h"

static const SpeciesInfo kSpecies[] = {
    {"dragon", 0, "head"},
    {"sylph", 120, "wings"},
    {"kraken", 200, "body"},
    {"wyrm", 300, "tail"},
    {"sprite", 90, "pattern"},
};

static int64_t abs_i64(int64_t value) {
    return value < 0 ? -value : value;
}

const SpeciesInfo *dom_species(const char *name) {
    int index = 0;
    if (name == NULL) {
        return NULL;
    }
    while (index < (int)(sizeof(kSpecies) / sizeof(kSpecies[0]))) {
        if (strcmp(kSpecies[index].name, name) == 0) {
            return &kSpecies[index];
        }
        index += 1;
    }
    return NULL;
}

bool dom_species_known(const char *name) {
    return dom_species(name) != NULL;
}

bool dom_part_known(const char *part) {
    return part != NULL && (strcmp(part, "head") == 0 || strcmp(part, "body") == 0
        || strcmp(part, "wings") == 0 || strcmp(part, "tail") == 0);
}

int64_t dom_part_tier(const Creature *creature, const char *part) {
    if (strcmp(part, "head") == 0) {
        return creature->head;
    }
    if (strcmp(part, "body") == 0) {
        return creature->body;
    }
    if (strcmp(part, "wings") == 0) {
        return creature->wings;
    }
    return creature->tail;
}

void dom_raise_tier(Creature *creature, const char *part) {
    if (strcmp(part, "head") == 0) {
        creature->head += 1;
    } else if (strcmp(part, "body") == 0) {
        creature->body += 1;
    } else if (strcmp(part, "wings") == 0) {
        creature->wings += 1;
    } else if (strcmp(part, "tail") == 0) {
        creature->tail += 1;
    }
    creature->gen += 1;
}

void dom_clone(Creature *dst, const Creature *src) {
    memcpy(dst, src, sizeof(Creature));
}

int64_t dom_symmetry_bp(const Creature *creature) {
    int64_t penalty = 900 * abs_i64(creature->head - creature->tail);
    penalty += 700 * abs_i64(creature->body - creature->wings);
    return 10000 - (penalty > 10000 ? 10000 : penalty);
}

int64_t dom_hue_bp(const Creature *creature) {
    const SpeciesInfo *species = dom_species(creature->species);
    int64_t distance = abs_i64(creature->hue - species->base_hue);
    if (distance > 360 - distance) {
        distance = 360 - distance;
    }
    return 10000 - (25 * distance > 10000 ? 10000 : 25 * distance);
}

int64_t dom_power(const Creature *creature) {
    const SpeciesInfo *species = dom_species(creature->species);
    int64_t bonus = strcmp(species->favored, "pattern") == 0
        ? 3 * creature->pattern : 3 * dom_part_tier(creature, species->favored);
    return 7 * creature->head + 5 * creature->body + 6 * creature->wings
        + 4 * creature->tail + 2 * creature->pattern + (creature->hue % 11) + bonus;
}

int64_t dom_rarity(const Creature *creature) {
    int64_t tiers = creature->head + creature->body + creature->wings + creature->tail;
    return 11 * tiers + 7 * creature->pattern + (creature->hue % 13) + 5 * creature->gen;
}

int64_t dom_score(const Creature *creature) {
    return dom_power(creature) * 100 + dom_symmetry_bp(creature) / 10
        + dom_hue_bp(creature) / 20 + dom_rarity(creature);
}

void dom_describe(const Creature *creature, char *out, size_t cap) {
    snprintf(out, cap, "CREATURE id=%s name=%s species=%s score=%" PRId64
        " rarity=%" PRId64 " gen=%" PRId64 " head=%" PRId64 " body=%" PRId64
        " wings=%" PRId64 " tail=%" PRId64 " pattern=%" PRId64 " hue=%" PRId64,
        creature->cid, creature->name, creature->species, dom_score(creature),
        dom_rarity(creature), creature->gen, creature->head, creature->body,
        creature->wings, creature->tail, creature->pattern, creature->hue);
}
