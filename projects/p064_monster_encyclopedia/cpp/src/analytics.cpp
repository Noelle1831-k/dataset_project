#include "app.hpp"

static std::string top_family(const std::vector<const Monster *> &rows) {
    std::map<std::string, int> counts;
    for (size_t index = 0; index < rows.size(); index += 1) {
        counts[rows[index]->family] += 1;
    }
    std::string best = "NONE";
    int best_count = 0;
    for (std::map<std::string, int>::const_iterator it = counts.begin();
         it != counts.end(); ++it) {
        if (it->second > best_count) {
            best = it->first;
            best_count = it->second;
        }
    }
    return best;
}

static int lower_median(const std::vector<int> &values) {
    int size = static_cast<int>(values.size());
    if (size == 0) {
        return 0;
    }
    return values[static_cast<size_t>((size - 1) / 2)];
}

MutationResult analytics_stats(const Store &state, const std::vector<std::string> &args) {
    if (args.size() > 1) {
        return make_err("ARG");
    }
    std::vector<const Monster *> rows;
    if (args.size() == 1) {
        if (!is_word(args[0], FAMILY_MAX)) {
            return make_err("ARG");
        }
        for (size_t index = 0; index < state.items.size(); index += 1) {
            if (state.items[index].family == args[0]) {
                rows.push_back(&state.items[index]);
            }
        }
    } else {
        for (size_t index = 0; index < state.items.size(); index += 1) {
            rows.push_back(&state.items[index]);
        }
    }
    int total = static_cast<int>(rows.size());
    if (total == 0) {
        return make_ok("STATS 0 0 0 0 0 0 0 NONE");
    }
    int defeated = 0;
    long long reward_total = 0;
    std::vector<int> threats;
    long long sum = 0;
    for (int index = 0; index < total; index += 1) {
        const Monster &mon = *rows[static_cast<size_t>(index)];
        if (mon.defeated) {
            defeated += 1;
            reward_total += mon.reward;
        }
        int score = threat_score(mon);
        threats.push_back(score);
        sum += score;
    }
    std::sort(threats.begin(), threats.end());
    int mean = static_cast<int>(sum / total);
    std::string text = "STATS " + std::to_string(total) + " " + std::to_string(defeated) +
        " " + std::to_string(reward_total) + " " + std::to_string(mean) + " " +
        std::to_string(lower_median(threats)) + " " + std::to_string(threats[total - 1]) +
        " " + std::to_string(threats[0]) + " " + top_family(rows);
    return make_ok(text);
}
