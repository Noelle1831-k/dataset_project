#include "app.hpp"

static const int RISK_CAP = 20000;

int base_weight(int sev) {
    return 5 * sev * (sev + 1);
}

std::map<std::string, int> src_counts(const std::vector<Event *> &events) {
    std::map<std::string, int> counts;
    for (size_t i = 0; i < events.size(); i += 1) {
        counts[events[i]->src] += 1;
    }
    return counts;
}

int risk_hundredths(const Event &ev, const std::map<std::string, int> &counts) {
    int weight = base_weight(ev.sev);
    int score = 100 * weight + 200 * ev.count + 10 * (100 - ev.conf);
    std::map<std::string, int>::const_iterator it = counts.find(ev.src);
    if (it != counts.end() && it->second >= 3) {
        score = (score * 21 + 10) / 20;
    }
    if (score > RISK_CAP) {
        score = RISK_CAP;
    }
    if (score < 0) {
        score = 0;
    }
    return score;
}

std::string level_of(int score) {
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

std::string fmt_hundredths(int score) {
    int value = score < 0 ? -score : score;
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%d.%02d", value / 100, value % 100);
    if (score < 0) {
        return "-" + std::string(buf);
    }
    return std::string(buf);
}

Stats aggregate(const std::vector<Event *> &events) {
    Stats stats;
    stats.n = static_cast<int>(events.size());
    stats.avg = 0;
    stats.high = 0;
    stats.low = 0;
    stats.uniq = 0;
    if (events.empty()) {
        return stats;
    }
    std::map<std::string, int> counts = src_counts(events);
    int total = 0;
    int high = 0;
    int low = -1;
    for (size_t i = 0; i < events.size(); i += 1) {
        int score = risk_hundredths(*events[i], counts);
        total += score;
        if (score > high) {
            high = score;
        }
        if (low < 0 || score < low) {
            low = score;
        }
    }
    int n = static_cast<int>(events.size());
    stats.avg = (2 * total + n) / (2 * n);
    stats.high = high;
    stats.low = low;
    stats.uniq = static_cast<int>(query_source_names(events).size());
    return stats;
}
