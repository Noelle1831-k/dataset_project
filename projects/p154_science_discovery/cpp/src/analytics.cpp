#include "app.hpp"

static long long median_lower(std::vector<long long> &scores) {
    if (scores.empty()) {
        return 0;
    }
    std::sort(scores.begin(), scores.end());
    size_t idx = (scores.size() - 1) / 2;
    return scores[idx];
}

void cmd_stats(Store &st, const std::vector<std::string> &parts,
               std::vector<std::string> &out) {
    if (parts.size() != 1) {
        out.push_back("ERR BAD_ARG");
        return;
    }
    long long experiment_count = 0;
    long long trial_count = 0;
    long long yield_sum = 0;
    long long spent = 0;
    long long budget = 0;
    std::map<std::string, long long> field_sums;
    for (size_t i = 0; i < st.exps.size(); i++) {
        Experiment &e = st.exps[i];
        if (!e.alive) {
            continue;
        }
        experiment_count += 1;
        yield_sum += e.yield_sum;
        spent += e.spent;
        budget += e.budget;
        std::map<std::string, long long>::iterator it = field_sums.find(e.field);
        if (it == field_sums.end()) {
            field_sums[e.field] = e.yield_sum;
        } else {
            it->second += e.yield_sum;
        }
    }
    std::vector<long long> scores;
    long long low = 0;
    long long high = 0;
    for (size_t i = 0; i < st.trials.size(); i++) {
        Trial &t = st.trials[i];
        if (!t.alive) {
            continue;
        }
        trial_count += 1;
        scores.push_back(t.score);
        if (t.score < LOW_CUT) {
            low += 1;
        } else if (t.score > HIGH_CUT) {
            high += 1;
        }
    }
    long long avg = 0;
    if (trial_count > 0) {
        avg = yield_sum / trial_count;
    }
    long long med = median_lower(scores);
    out.push_back("STATS TOTAL " + std::to_string(experiment_count) + " " +
                  std::to_string(trial_count) + " " + std::to_string(yield_sum) + " " +
                  std::to_string(spent) + " " + std::to_string(budget));
    out.push_back("STATS AVG " + std::to_string(avg));
    out.push_back("STATS MEDIAN " + std::to_string(med));
    out.push_back("STATS OUTLIERS " + std::to_string(low) + " " + std::to_string(high));
    out.push_back("STATS FIELDS " + std::to_string((long long)field_sums.size()));
    std::string best = "";
    long long best_sum = 0;
    bool has_best = false;
    for (std::map<std::string, long long>::iterator it = field_sums.begin();
         it != field_sums.end(); ++it) {
        if (!has_best || it->second > best_sum) {
            best = it->first;
            best_sum = it->second;
            has_best = true;
        }
    }
    if (!has_best) {
        out.push_back("STATS TOPFIELD NONE 0");
    } else {
        out.push_back("STATS TOPFIELD " + best + " " + std::to_string(best_sum));
    }
}
