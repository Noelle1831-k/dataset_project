#include "app.h"

void newState(State *state) {
    memset(state, 0, sizeof(State));
    state->budget = BUDGET_START;
}

Device *findDevice(State *state, const char *devId) {
    int i = 0;
    while (i < state->n_devices) {
        if (strcmp(state->devices[i].id, devId) == 0) {
            return &state->devices[i];
        }
        i += 1;
    }
    return NULL;
}

Vuln *findVuln(State *state, const char *vulnId) {
    int i = 0;
    while (i < state->n_vulns) {
        if (strcmp(state->vulns[i].vid, vulnId) == 0) {
            return &state->vulns[i];
        }
        i += 1;
    }
    return NULL;
}

int openCount(State *state, const char *devId) {
    int total = 0;
    int i = 0;
    while (i < state->n_vulns) {
        if (strcmp(state->vulns[i].dev, devId) == 0 && !state->vulns[i].patched) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int patchedCount(State *state, const char *devId) {
    int total = 0;
    int i = 0;
    while (i < state->n_vulns) {
        if (strcmp(state->vulns[i].dev, devId) == 0 && state->vulns[i].patched) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int verdictCount(State *state, const char *devId, const char *verdict) {
    int total = 0;
    int i = 0;
    while (i < state->n_attempts) {
        if (strcmp(state->attempts[i].dev, devId) == 0 &&
            strcmp(state->attempts[i].verdict, verdict) == 0) {
            total += 1;
        }
        i += 1;
    }
    return total;
}

int addDevice(State *state, const char *devId, const char *name, const char *cls, int crit) {
    if (state->n_devices >= MAX_DEVICES) {
        return 0;
    }
    Device *dev = &state->devices[state->n_devices];
    copyStr(dev->id, devId);
    copyStr(dev->name, name);
    copyStr(dev->cls, cls);
    dev->crit = crit;
    state->n_devices += 1;
    return 1;
}

int addVuln(State *state, const char *devId, const char *vulnId, int sev, int cvss) {
    if (state->n_vulns >= MAX_VULNS) {
        return 0;
    }
    Vuln *vuln = &state->vulns[state->n_vulns];
    copyStr(vuln->vid, vulnId);
    copyStr(vuln->dev, devId);
    vuln->sev = sev;
    vuln->cvss = cvss;
    vuln->patched = 0;
    state->n_vulns += 1;
    return 1;
}

int dropVuln(State *state, const char *vulnId) {
    int i = 0;
    while (i < state->n_vulns) {
        if (strcmp(state->vulns[i].vid, vulnId) == 0) {
            int j = i;
            while (j + 1 < state->n_vulns) {
                state->vulns[j] = state->vulns[j + 1];
                j += 1;
            }
            state->n_vulns -= 1;
            return 1;
        }
        i += 1;
    }
    return 0;
}

int dropDevice(State *state, const char *devId) {
    int i = 0;
    while (i < state->n_devices) {
        if (strcmp(state->devices[i].id, devId) == 0) {
            int j = i;
            while (j + 1 < state->n_devices) {
                state->devices[j] = state->devices[j + 1];
                j += 1;
            }
            state->n_devices -= 1;
            break;
        }
        i += 1;
    }
    int kept = 0;
    i = 0;
    while (i < state->n_vulns) {
        if (strcmp(state->vulns[i].dev, devId) != 0) {
            state->vulns[kept] = state->vulns[i];
            kept += 1;
        }
        i += 1;
    }
    state->n_vulns = kept;
    kept = 0;
    i = 0;
    while (i < state->n_attempts) {
        if (strcmp(state->attempts[i].dev, devId) != 0) {
            state->attempts[kept] = state->attempts[i];
            kept += 1;
        }
        i += 1;
    }
    state->n_attempts = kept;
    return 1;
}

int addAttempt(State *state, const char *devId, const char *verdict) {
    if (state->n_attempts >= MAX_ATTEMPTS) {
        return 0;
    }
    Attempt *att = &state->attempts[state->n_attempts];
    copyStr(att->dev, devId);
    copyStr(att->verdict, verdict);
    state->n_attempts += 1;
    return 1;
}

int dropLastAttempt(State *state, const char *devId) {
    int i = state->n_attempts - 1;
    while (i >= 0) {
        if (strcmp(state->attempts[i].dev, devId) == 0) {
            int j = i;
            while (j + 1 < state->n_attempts) {
                state->attempts[j] = state->attempts[j + 1];
                j += 1;
            }
            state->n_attempts -= 1;
            return 1;
        }
        i -= 1;
    }
    return 0;
}
