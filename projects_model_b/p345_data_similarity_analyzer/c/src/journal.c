#include "common.h"
static State journal_states[JRN_MAX_SNAPSHOTS];
void jrn_init(Journal *jrn) {
    jrn->states = journal_states;
    jrn->size = 1;
    jrn->capacity = JRN_MAX_SNAPSHOTS;
    journal_states[0].count = 0;
    strcpy(journal_states[0].action, "BASE");
}
int jrn_record(Journal *jrn, const char *action, const State *state) {
    if (jrn->size >= jrn->capacity) {
        return -1;
    }
    int slot = jrn->size;
    jrn->states[slot] = *state;
    strncpy(jrn->states[slot].action, action, sizeof(jrn->states[slot].action) - 1);
    jrn->states[slot].action[sizeof(jrn->states[slot].action) - 1] = '\0';
    jrn->size++;
    return slot;
}
int jrn_version(const Journal *jrn) {
    return jrn->size - 1;
}
StatusCode jrn_rollback(Journal *jrn, int steps, State **restored, int *version) {
    if (steps < 0 || steps >= jrn->size) {
        return ST_RANGE;
    }
    int target = jrn->size - 1 - steps;
    *restored = &jrn->states[target];
    jrn->size = target + 1;
    *version = target;
    return ST_OK;
}
