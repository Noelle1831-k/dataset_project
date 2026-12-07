#include "app.hpp"

std::string stats_line(const Store &store) {
    std::vector<Alert> all = store_sorted(store);
    int total = static_cast<int>(all.size());
    int active = 0;
    int mitigated = 0;
    int sev_sum = 0;
    int score_sum = 0;
    int max_score = 0;
    const char *types[5] = {"MALWARE", "INTRUSION", "PHISHING", "DDOS",
                            "EXFIL"};
    int counts[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < total; i++) {
        const Alert &alert = all[i];
        if (alert.status == "ACTIVE") {
            active += 1;
        } else if (alert.status == "MITIGATED") {
            mitigated += 1;
        }
        sev_sum += alert.severity;
        score_sum += alert.score;
        if (alert.score > max_score) {
            max_score = alert.score;
        }
        for (int t = 0; t < 5; t++) {
            if (alert.atype == types[t]) {
                counts[t] += 1;
            }
        }
    }
    int avg_sev = 0;
    int avg_score = 0;
    if (total > 0) {
        avg_sev = sev_sum / total;
        avg_score = score_sum / total;
    }
    std::string line = "STATS total=" + std::to_string(total);
    line += " active=" + std::to_string(active);
    line += " mitigated=" + std::to_string(mitigated);
    line += " avg_sev=" + std::to_string(avg_sev);
    line += " avg_score=" + std::to_string(avg_score);
    line += " max_score=" + std::to_string(max_score);
    line += " types=";
    for (int t = 0; t < 5; t++) {
        if (t > 0) {
            line += ",";
        }
        line += types[t];
        line += ":" + std::to_string(counts[t]);
    }
    return line;
}
