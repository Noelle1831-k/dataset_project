#include "common.h"

static int compare_artifacts(const void *left, const void *right) {
    const Artifact *a = left;
    const Artifact *b = right;
    if (a->value != b->value) { return a->value > b->value ? -1 : 1; }
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}

static int compare_runs(const void *left, const void *right) {
    const RunRecord *a = left;
    const RunRecord *b = right;
    if (a->score != b->score) { return a->score > b->score ? -1 : 1; }
    return a->run < b->run ? -1 : (a->run > b->run ? 1 : 0);
}

int srch_top_artifacts(const Expedition *state, int64_t min_value, int64_t limit,
                       Artifact output[], int capacity) {
    Artifact ordered[MAX_FINDS];
    int chosen = 0;
    for (int i = 0; i < state->find_count; i++) {
        if (state->finds[i].value >= min_value) { ordered[chosen++] = state->finds[i]; }
    }
    qsort(ordered, (size_t)chosen, sizeof(Artifact), compare_artifacts);
    if (limit < chosen) { chosen = (int)limit; }
    if (chosen > capacity) { chosen = capacity; }
    for (int i = 0; i < chosen; i++) { output[i] = ordered[i]; }
    return chosen;
}

int srch_top_runs(const Expedition *state, int64_t limit, RunRecord output[], int capacity) {
    RunRecord ordered[MAX_RUNS];
    int chosen = state->run_count;
    for (int i = 0; i < chosen; i++) { ordered[i] = state->runs[i]; }
    qsort(ordered, (size_t)chosen, sizeof(RunRecord), compare_runs);
    if (limit < chosen) { chosen = (int)limit; }
    if (chosen > capacity) { chosen = capacity; }
    for (int i = 0; i < chosen; i++) { output[i] = ordered[i]; }
    return chosen;
}

int64_t srch_collected_count(const Expedition *state) {
    int64_t total = 0;
    for (int i = 0; i < state->find_count; i++) { total += state->finds[i].collected ? 1 : 0; }
    return total;
}
