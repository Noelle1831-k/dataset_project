#include "app.h"

#define RISK_CAP 20000

int base_weight(int sev) {
    return 5 * sev * (sev + 1);
}

int src_counts(Event **events, int n, char names[][MAX_ID], int *counts, int max_names) {
    int i = 0;
    int uniq = 0;
    for (i = 0; i < n; i += 1) {
        int j = 0;
        int slot = -1;
        for (j = 0; j < uniq; j += 1) {
            if (strcmp(names[j], events[i]->src) == 0) {
                slot = j;
                break;
            }
        }
        if (slot < 0 && uniq < max_names) {
            slot = uniq;
            snprintf(names[slot], MAX_ID, "%s", events[i]->src);
            counts[slot] = 0;
            uniq += 1;
        }
        if (slot >= 0) {
            counts[slot] += 1;
        }
    }
    return uniq;
}

int risk_hundredths(const Event *ev, char names[][MAX_ID], int *counts, int uniq) {
    int weight = base_weight(ev->sev);
    int score = 100 * weight + 200 * ev->count + 10 * (100 - ev->conf);
    int i = 0;
    for (i = 0; i < uniq; i += 1) {
        if (strcmp(names[i], ev->src) == 0 && counts[i] >= 3) {
            score = (score * 21 + 10) / 20;
            break;
        }
    }
    if (score > RISK_CAP) {
        score = RISK_CAP;
    }
    if (score < 0) {
        score = 0;
    }
    return score;
}

const char *level_of(int score) {
    if (score < 4000) {
        return "LOW";
    }
    if (score < 9000) {
        return "MOD";
    }
    if (score < 14000) {
        return "HIGH";
    }
    return "CRIT";
}

void fmt_hundredths(int score, char *buf, int cap) {
    int value = score < 0 ? -score : score;
    if (score < 0) {
        snprintf(buf, (size_t)cap, "-%d.%02d", value / 100, value % 100);
    } else {
        snprintf(buf, (size_t)cap, "%d.%02d", value / 100, value % 100);
    }
}

Stats aggregate(Event **events, int n) {
    Stats stats;
    char names[MAX_EVENTS][MAX_ID];
    int counts[MAX_EVENTS];
    int uniq = 0;
    int total = 0;
    int high = 0;
    int low = -1;
    int i = 0;
    stats.n = n;
    stats.avg = 0;
    stats.high = 0;
    stats.low = 0;
    stats.uniq = 0;
    if (n <= 0) {
        return stats;
    }
    uniq = src_counts(events, n, names, counts, MAX_EVENTS);
    for (i = 0; i < n; i += 1) {
        int score = risk_hundredths(events[i], names, counts, uniq);
        total += score;
        if (score > high) {
            high = score;
        }
        if (low < 0 || score < low) {
            low = score;
        }
    }
    stats.avg = (2 * total + n) / (2 * n);
    stats.high = high;
    stats.low = low;
    stats.uniq = uniq;
    return stats;
}
