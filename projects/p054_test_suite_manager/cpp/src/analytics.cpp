#include "app.hpp"

ll meanScore(const std::vector<CaseItem> &cases) {
    if (cases.empty()) {
        return 0;
    }
    ll total = 0;
    for (size_t i = 0; i < cases.size(); ++i) {
        total += scoreOf(cases[i]);
    }
    return total / static_cast<ll>(cases.size());
}

int lowerMedian(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    size_t at = (values.size() - 1) / 2;
    return values[at];
}

int overBudgetCount(const Store &st) {
    int count = 0;
    std::map<std::string, long long>::const_iterator it = st.suites.begin();
    for (; it != st.suites.end(); ++it) {
        ll budget = it->second;
        ll used = foldDurations(st, it->first);
        if (used > budget) {
            count += 1;
        }
    }
    return count;
}

std::vector<std::string> cmdStats(Store &st, History &hist, const std::vector<std::string> &toks) {
    (void)hist;
    std::vector<std::string> out;
    if (toks.size() > 1) {
        out.push_back("ERR ARG");
        return out;
    }
    std::vector<CaseItem> cases;
    std::map<std::string, CaseItem>::const_iterator it = st.cases.begin();
    for (; it != st.cases.end(); ++it) {
        cases.push_back(it->second);
    }
    ll totalDuration = 0;
    std::vector<int> durations;
    for (size_t i = 0; i < cases.size(); ++i) {
        totalDuration += cases[i].duration;
        durations.push_back(cases[i].duration);
    }
    out.push_back(
        "STATS cases=" + std::to_string(cases.size()) + " suites=" +
        std::to_string(st.suites.size()) + " total_duration=" + std::to_string(totalDuration) +
        " mean_score=" + std::to_string(meanScore(cases)) + " p50_duration=" +
        std::to_string(lowerMedian(durations)) + " over_budget=" +
        std::to_string(overBudgetCount(st)));
    return out;
}
