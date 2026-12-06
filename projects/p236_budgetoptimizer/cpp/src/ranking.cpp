#include "app.hpp"

std::vector<Entry> rank_expenses(const std::vector<Entry> &entries) {
    std::vector<Entry> ordered = entries;
    std::sort(ordered.begin(), ordered.end(), [](const Entry &a, const Entry &b) {
        if (a.cents != b.cents) {
            return a.cents > b.cents;
        }
        return a.id < b.id;
    });
    return ordered;
}

CutPlan greedy_cut(const std::vector<Entry> &entries, long long target) {
    CutPlan plan;
    plan.possible = false;
    plan.acc = 0;
    plan.max_cut = 0;
    std::vector<Entry> pool = rank_expenses(entries);
    std::size_t idx = 0;
    while (idx < pool.size()) {
        Entry cand = pool[idx];
        idx += 1;
        if (cand.cents <= 0) {
            continue;
        }
        plan.chosen.push_back(cand);
        plan.acc += cand.cents;
        if (plan.acc >= target) {
            break;
        }
    }
    if (plan.acc < target) {
        for (std::size_t i = 0; i < pool.size(); ++i) {
            plan.max_cut += pool[i].cents;
        }
        return plan;
    }
    plan.possible = true;
    return plan;
}

std::vector<std::pair<std::string, long long> > top_categories(
    const std::map<std::string, long long> &totals, long long n) {
    std::vector<std::pair<std::string, long long> > items;
    for (std::map<std::string, long long>::const_iterator it = totals.begin();
         it != totals.end(); ++it) {
        items.push_back(std::make_pair(it->first, it->second));
    }
    std::sort(items.begin(), items.end(),
              [](const std::pair<std::string, long long> &a,
                 const std::pair<std::string, long long> &b) {
        if (a.second != b.second) {
            return a.second > b.second;
        }
        return a.first < b.first;
    });
    std::vector<std::pair<std::string, long long> > out;
    for (std::size_t i = 0; i < items.size() && static_cast<long long>(i) < n; ++i) {
        out.push_back(items[i]);
    }
    return out;
}
