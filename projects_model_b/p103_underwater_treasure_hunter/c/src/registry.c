#include "common.h"

void reg_init(Registry *registry, Expedition *state) { registry->state = state; }
void reg_bind(Registry *registry, Expedition *state) { registry->state = state; }

Artifact *reg_find(Registry *registry, int id) {
    for (int i = 0; i < registry->state->find_count; i++) {
        if (registry->state->finds[i].id == id) { return &registry->state->finds[i]; }
    }
    return NULL;
}

Artifact *reg_add(Registry *registry, const Artifact *artifact) {
    if (registry->state->find_count >= MAX_FINDS) { return NULL; }
    Expedition *state = registry->state;
    state->finds[state->find_count] = *artifact;
    state->find_count++;
    return &state->finds[state->find_count - 1];
}

void reg_collect(Registry *registry, Artifact *artifact) {
    Expedition *state = registry->state;
    artifact->collected = 1;
    state->cargo_count++;
    state->cargo_weight += artifact->weight;
    state->cargo_value += artifact->value;
}

void reg_archive(Registry *registry, const RunRecord *record) {
    Expedition *state = registry->state;
    if (state->run_count >= MAX_RUNS) { return; }
    state->runs[state->run_count] = *record;
    state->run_count++;
}
