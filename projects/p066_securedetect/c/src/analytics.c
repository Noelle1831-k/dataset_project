#include "app.h"

void stats_line(const Store *store, char *out, size_t size) {
    Alert all[STORE_CAPACITY];
    int total = store_sorted(store, all);
    int active = 0;
    int mitigated = 0;
    int sev_sum = 0;
    int score_sum = 0;
    int max_score = 0;
    const char *types[5] = {"MALWARE", "INTRUSION", "PHISHING", "DDOS",
                            "EXFIL"};
    int counts[5] = {0, 0, 0, 0, 0};
    int i = 0;
    while (i < total) {
        const Alert *alert = &all[i];
        if (strcmp(alert->status, "ACTIVE") == 0) {
            active += 1;
        } else if (strcmp(alert->status, "MITIGATED") == 0) {
            mitigated += 1;
        }
        sev_sum += alert->severity;
        score_sum += alert->score;
        if (alert->score > max_score) {
            max_score = alert->score;
        }
        int t = 0;
        while (t < 5) {
            if (strcmp(alert->atype, types[t]) == 0) {
                counts[t] += 1;
            }
            t += 1;
        }
        i += 1;
    }
    int avg_sev = 0;
    int avg_score = 0;
    if (total > 0) {
        avg_sev = sev_sum / total;
        avg_score = score_sum / total;
    }
    char line[512];
    snprintf(line, sizeof(line),
             "STATS total=%d active=%d mitigated=%d avg_sev=%d avg_score=%d "
             "max_score=%d types=",
             total, active, mitigated, avg_sev, avg_score, max_score);
    int t = 0;
    while (t < 5) {
        char piece[64];
        snprintf(piece, sizeof(piece), "%s%s:%d", t > 0 ? "," : "", types[t],
                 counts[t]);
        size_t room = sizeof(line) - strlen(line) - 1;
        strncat(line, piece, room);
        t += 1;
    }
    snprintf(out, size, "%s", line);
}
