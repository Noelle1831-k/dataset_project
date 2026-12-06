#include "app.h"

void renderStats(State *state) {
    int nDev = state->n_devices;
    int nVuln = state->n_vulns;
    int opens = 0;
    int patched = 0;
    int blocked = 0;
    int i = 0;
    while (i < state->n_vulns) {
        if (state->vulns[i].patched) {
            patched += 1;
        } else {
            opens += 1;
        }
        i += 1;
    }
    i = 0;
    while (i < state->n_attempts) {
        if (strcmp(state->attempts[i].verdict, "BLOCK") == 0) {
            blocked += 1;
        }
        i += 1;
    }
    int values[MAX_DEVICES];
    int n = 0;
    i = 0;
    while (i < nDev) {
        values[n] = scoreDevice(state, &state->devices[i]);
        n += 1;
        i += 1;
    }
    i = 1;
    while (i < n) {
        int key = values[i];
        int j = i - 1;
        while (j >= 0 && key < values[j]) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = key;
        i += 1;
    }
    int total = 0;
    i = 0;
    while (i < n) {
        total += values[i];
        i += 1;
    }
    int mean = 0;
    if (nDev > 0) {
        mean = total / nDev;
    }
    int median = 0;
    if (n > 0) {
        median = values[(n - 1) / 2];
    }
    const char *top = "-";
    ScorePair pairs[MAX_DEVICES];
    int np = buildScores(state, pairs);
    i = 1;
    while (i < np) {
        ScorePair key = pairs[i];
        int j = i - 1;
        while (j >= 0 && pairBefore(&key, &pairs[j])) {
            pairs[j + 1] = pairs[j];
            j -= 1;
        }
        pairs[j + 1] = key;
        i += 1;
    }
    if (np > 0) {
        top = pairs[0].id;
    }
    printf("STATS dev=%d vuln=%d open=%d patched=%d blocked=%d total=%d mean=%d median=%d top=%s\n",
           nDev, nVuln, opens, patched, blocked, total, mean, median, top);
}
