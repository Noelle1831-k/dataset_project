#include "app.h"

int scoreDevice(State *state, const Device *dev) {
    int total = classBase(dev->cls) + dev->crit * 30;
    int i = 0;
    while (i < state->n_vulns) {
        Vuln *vuln = &state->vulns[i];
        if (strcmp(vuln->dev, dev->id) == 0) {
            if (vuln->patched) {
                total += 5;
            } else {
                total += vuln->sev * 20 + vuln->cvss / 100;
            }
        }
        i += 1;
    }
    total += 15 * verdictCount(state, dev->id, "BLOCK");
    total += 5 * verdictCount(state, dev->id, "DENY");
    return total;
}

int buildScores(State *state, ScorePair *out) {
    int n = 0;
    int i = 0;
    while (i < state->n_devices) {
        copyStr(out[n].id, state->devices[i].id);
        out[n].score = scoreDevice(state, &state->devices[i]);
        n += 1;
        i += 1;
    }
    return n;
}

int pairBefore(const ScorePair *a, const ScorePair *b) {
    if (a->score != b->score) {
        return a->score > b->score;
    }
    return strcmp(a->id, b->id) < 0;
}

int rankDevices(State *state, int k, ScorePair *out) {
    int n = buildScores(state, out);
    int i = 1;
    while (i < n) {
        ScorePair key = out[i];
        int j = i - 1;
        while (j >= 0 && pairBefore(&key, &out[j])) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
        i += 1;
    }
    if (k > n) {
        k = n;
    }
    return k;
}
