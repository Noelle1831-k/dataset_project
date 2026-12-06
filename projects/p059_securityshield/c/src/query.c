#include "app.h"

void renderList(State *state, const char *cls) {
    Device *chosen[MAX_DEVICES];
    int n = 0;
    int i = 0;
    while (i < state->n_devices) {
        Device *dev = &state->devices[i];
        if (strcmp(cls, "ALL") == 0 || strcmp(dev->cls, cls) == 0) {
            chosen[n] = dev;
            n += 1;
        }
        i += 1;
    }
    i = 1;
    while (i < n) {
        Device *key = chosen[i];
        int j = i - 1;
        while (j >= 0 && strcmp(key->id, chosen[j]->id) < 0) {
            chosen[j + 1] = chosen[j];
            j -= 1;
        }
        chosen[j + 1] = key;
        i += 1;
    }
    printf("LIST %d\n", n);
    i = 0;
    while (i < n) {
        Device *dev = chosen[i];
        printf("%s %s %d %d %d\n", dev->id, dev->cls, dev->crit,
               scoreDevice(state, dev), openCount(state, dev->id));
        i += 1;
    }
}

void renderOpen(State *state, const char *devId) {
    Vuln *opens[MAX_VULNS];
    int n = 0;
    int i = 0;
    while (i < state->n_vulns) {
        Vuln *vuln = &state->vulns[i];
        if (strcmp(vuln->dev, devId) == 0 && !vuln->patched) {
            opens[n] = vuln;
            n += 1;
        }
        i += 1;
    }
    i = 1;
    while (i < n) {
        Vuln *key = opens[i];
        int j = i - 1;
        while (j >= 0) {
            Vuln *cur = opens[j];
            int before = 0;
            if (key->sev != cur->sev) {
                before = key->sev > cur->sev;
            } else if (key->cvss != cur->cvss) {
                before = key->cvss > cur->cvss;
            } else {
                before = strcmp(key->vid, cur->vid) < 0;
            }
            if (!before) {
                break;
            }
            opens[j + 1] = opens[j];
            j -= 1;
        }
        opens[j + 1] = key;
        i += 1;
    }
    printf("OPEN %d\n", n);
    i = 0;
    while (i < n) {
        printf("%s %d %d\n", opens[i]->vid, opens[i]->sev, opens[i]->cvss);
        i += 1;
    }
}
