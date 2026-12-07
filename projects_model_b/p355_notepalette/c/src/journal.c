#include "common.h"

void jrn_init(Journal *journal) {
    memset(journal, 0, sizeof(*journal));
}

int jrn_attach(Journal *journal, const char *pid) {
    if (journal->count >= MAX_PALETTES) return 0;
    JournalChain *chain = &journal->chains[journal->count++];
    chain->capacity = 4;
    chain->count = 0;
    snprintf(chain->pid, sizeof(chain->pid), "%s", pid);
    chain->states = (Color *)calloc((size_t)chain->capacity * MAX_COLORS, sizeof(Color));
    chain->counts = (int *)calloc((size_t)chain->capacity, sizeof(int));
    if (chain->states == NULL || chain->counts == NULL) return 0;
    chain->count = 1;
    chain->counts[0] = 0;
    return 1;
}

static JournalChain *locate(Journal *journal, const char *pid) {
    for (int i = 0; i < journal->count; i++) {
        JournalChain *chain = &journal->chains[i];
        if (strcmp(chain->pid, pid) == 0) return chain;
    }
    return NULL;
}

int jrn_record(Journal *journal, const char *pid, const Color colors[], int count) {
    JournalChain *chain = locate(journal, pid);
    if (chain == NULL) return 0;
    if (chain->count >= chain->capacity) {
        int next = chain->capacity * 2;
        if (next > MAX_SNAPSHOTS) next = MAX_SNAPSHOTS;
        if (next <= chain->capacity) return 0;
        Color *states = (Color *)realloc(chain->states,
                                         (size_t)next * MAX_COLORS * sizeof(Color));
        if (states == NULL) return 0;
        chain->states = states;
        int *counts = (int *)realloc(chain->counts, (size_t)next * sizeof(int));
        if (counts == NULL) return 0;
        chain->counts = counts;
        chain->capacity = next;
    }
    int snapshot = chain->count;
    chain->counts[snapshot] = count;
    dom_copy_colors(&chain->states[snapshot * MAX_COLORS], colors, count);
    chain->count++;
    return 1;
}

int jrn_depth(Journal *journal, const char *pid) {
    JournalChain *chain = locate(journal, pid);
    return chain == NULL ? 0 : chain->count - 1;
}

int jrn_rollback(Journal *journal, const char *pid, int steps, Color out[], int *count) {
    JournalChain *chain = locate(journal, pid);
    if (chain == NULL || steps < 1 || steps >= chain->count) return 0;
    int target = chain->count - steps - 1;
    int snap_count = chain->counts[target];
    dom_copy_colors(out, &chain->states[target * MAX_COLORS], snap_count);
    *count = snap_count;
    chain->count = target + 1;
    return 1;
}
