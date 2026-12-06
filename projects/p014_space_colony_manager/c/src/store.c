#include "app.h"

void colony_init(Colony *colony, const char *planet, long long credits, long long alloys) {
    memset(colony, 0, sizeof(Colony));
    colony->active = 1;
    snprintf(colony->planet, sizeof(colony->planet), "%s", planet);
    colony->credits = credits;
    colony->alloys = alloys;
    colony->energy = 30;
    colony->food = 20;
    colony->pop = 4;
    colony->next_id = 1;
    colony->nstructs = 0;
}

int colony_capacity(const Colony *colony) {
    int cap = 4;
    int index;
    for (index = 0; index < colony->nstructs; index += 1) {
        if (colony->structures[index].kind == KIND_HAB) {
            cap += colony->structures[index].level * 4;
        }
    }
    return cap;
}

int colony_total_levels(const Colony *colony) {
    int total = 0;
    int index;
    for (index = 0; index < colony->nstructs; index += 1) {
        total += colony->structures[index].level;
    }
    return total;
}

Structure *lookup_structure(Colony *colony, int id) {
    int index;
    for (index = 0; index < colony->nstructs; index += 1) {
        if (colony->structures[index].id == id) {
            return &colony->structures[index];
        }
    }
    return NULL;
}
