#include "common.h"

const PlanetInfo *dom_planet(const char *name) {
    static const PlanetInfo table[] = {
        {5, 2}, {10, 3}, {15, 4}};
    static const char *names[] = {"luna", "mars", "europa"};
    for (int i = 0; i < 3; i++) {
        if (strcmp(name, names[i]) == 0) {
            return &table[i];
        }
    }
    return NULL;
}

const StructureInfo *dom_base(const char *kind) {
    static const StructureInfo table[] = {
        {50, 10}, {40, 10}, {60, 15}, {70, 20}, {30, 5}};
    static const char *names[] = {"habitat", "farm", "extractor", "lab", "solar"};
    for (int i = 0; i < 5; i++) {
        if (strcmp(kind, names[i]) == 0) {
            return &table[i];
        }
    }
    return NULL;
}

void dom_create(Colony *colony, const char *id, const char *planet) {
    memset(colony, 0, sizeof(*colony));
    snprintf(colony->id, ID_CAP, "%s", id);
    snprintf(colony->planet, NAME_CAP, "%s", planet);
    colony->tick = 0;
    colony->pop = 20;
    colony->credits = 220;
    colony->minerals = 120;
    colony->food = 60;
    colony->oxygen = 40;
    colony->research = 0;
    colony->nstruct = 0;
}

int dom_structure_index(const Colony *colony, const char *kind) {
    for (int i = 0; i < colony->nstruct; i++) {
        if (strcmp(colony->structures[i].type, kind) == 0) {
            return i;
        }
    }
    return -1;
}

int64_t dom_structure_level(const Colony *colony, const char *kind) {
    int index = dom_structure_index(colony, kind);
    return index < 0 ? 0 : colony->structures[index].level;
}

int64_t dom_capacity(const Colony *colony) {
    return 80 + dom_structure_level(colony, "habitat") * 50;
}

int64_t dom_score(const Colony *colony) {
    int64_t levels = 0;
    for (int i = 0; i < colony->nstruct; i++) {
        levels += colony->structures[i].level;
    }
    const PlanetInfo *planet = dom_planet(colony->planet);
    int64_t bonus = planet == NULL ? 0 : planet->bonus;
    return colony->pop * 5 + colony->credits / 10 + colony->minerals / 4
        + colony->food / 5 + colony->oxygen / 5 + colony->research * 3
        + levels * 20 + bonus;
}

bool dom_invariants(const Colony *colony) {
    if (colony->pop < 0 || colony->credits < 0 || colony->minerals < 0
        || colony->food < 0 || colony->oxygen < 0 || colony->research < 0) {
        return false;
    }
    for (int i = 0; i < colony->nstruct; i++) {
        int level = colony->structures[i].level;
        if (level <= 0 || level > 5) {
            return false;
        }
    }
    return true;
}
