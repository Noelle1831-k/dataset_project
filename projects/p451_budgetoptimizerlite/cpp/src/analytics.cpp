#include "app.hpp"

#include <algorithm>

static void totals(Store &st, long long &income, long long &expense) {
    income = 0;
    expense = 0;
    std::vector<Entry> incs = st.incomes();
    for (int i = 0; i < static_cast<int>(incs.size()); i += 1) {
        income += incs[i].amount;
    }
    std::vector<Entry> exps = st.expenses();
    for (int i = 0; i < static_cast<int>(exps.size()); i += 1) {
        expense += exps[i].amount;
    }
}

static void goal_block(Store &st, long long &count, long long &goalSum,
                       long long &covered) {
    count = static_cast<long long>(over_goal(st).size());
    goalSum = 0;
    covered = 0;
    std::vector<Entry> exps = st.expenses();
    for (int i = 0; i < static_cast<int>(exps.size()); i += 1) {
        Entry e = exps[i];
        goalSum += e.goal;
        if (e.goal <= 0) {
            continue;
        }
        long long ratio = (static_cast<long long>(e.amount) * 10000) / e.goal;
        if (ratio >= 10000) {
            covered += e.amount;
        }
    }
}

static void averages(Store &st, long long &avgExp, long long &avgInc) {
    std::vector<Entry> exps = st.expenses();
    std::vector<Entry> incs = st.incomes();
    long long expTotal = 0;
    for (int i = 0; i < static_cast<int>(exps.size()); i += 1) {
        expTotal += exps[i].amount;
    }
    long long incTotal = 0;
    for (int i = 0; i < static_cast<int>(incs.size()); i += 1) {
        incTotal += incs[i].amount;
    }
    avgExp = 0;
    if (!exps.empty()) {
        avgExp = expTotal / static_cast<long long>(exps.size());
    }
    avgInc = 0;
    if (!incs.empty()) {
        avgInc = incTotal / static_cast<long long>(incs.size());
    }
}

static long long lower_median(std::vector<int> values) {
    if (values.empty()) {
        return 0;
    }
    std::sort(values.begin(), values.end());
    int idx = (static_cast<int>(values.size()) - 1) / 2;
    return values[idx];
}

static void medians(Store &st, long long &medExp, long long &medInc) {
    std::vector<int> expAmounts;
    std::vector<Entry> exps = st.expenses();
    for (int i = 0; i < static_cast<int>(exps.size()); i += 1) {
        expAmounts.push_back(exps[i].amount);
    }
    std::vector<int> incAmounts;
    std::vector<Entry> incs = st.incomes();
    for (int i = 0; i < static_cast<int>(incs.size()); i += 1) {
        incAmounts.push_back(incs[i].amount);
    }
    medExp = lower_median(expAmounts);
    medInc = lower_median(incAmounts);
}

static void top_category(Store &st, std::string &cat, long long &catTotal,
                         long long &share) {
    std::map<std::string, long long> buckets;
    long long expTotal = 0;
    std::vector<Entry> exps = st.expenses();
    for (int i = 0; i < static_cast<int>(exps.size()); i += 1) {
        expTotal += exps[i].amount;
        std::map<std::string, long long>::iterator it = buckets.find(exps[i].cat);
        if (it == buckets.end()) {
            buckets[exps[i].cat] = exps[i].amount;
        } else {
            it->second += exps[i].amount;
        }
    }
    if (buckets.empty()) {
        cat = "-";
        catTotal = 0;
        share = 0;
        return;
    }
    std::map<std::string, long long>::iterator best = buckets.begin();
    std::map<std::string, long long>::iterator it = buckets.begin();
    while (it != buckets.end()) {
        if (it->second > best->second) {
            best = it;
        }
        ++it;
    }
    cat = best->first;
    catTotal = best->second;
    if (expTotal == 0) {
        share = 0;
    } else {
        share = (catTotal * 10000) / expTotal;
    }
}

std::vector<std::string> stats(Store &st, const std::vector<std::string> &tokens) {
    std::vector<std::string> lines;
    if (tokens.size() != 1) {
        lines.push_back("ERR SYNTAX");
        return lines;
    }
    long long income = 0;
    long long expense = 0;
    totals(st, income, expense);
    long long net = income - expense;
    long long balance = net > 0 ? net : 0;
    long long count = 0;
    long long goalSum = 0;
    long long covered = 0;
    goal_block(st, count, goalSum, covered);
    long long avgExp = 0;
    long long avgInc = 0;
    averages(st, avgExp, avgInc);
    long long medExp = 0;
    long long medInc = 0;
    medians(st, medExp, medInc);
    std::string cat;
    long long catTotal = 0;
    long long share = 0;
    top_category(st, cat, catTotal, share);
    char buf[220];
    std::snprintf(buf, sizeof(buf), "BAL %lld %lld %lld %lld",
                  income, expense, net, balance);
    lines.push_back(std::string(buf));
    std::snprintf(buf, sizeof(buf), "GOALS %lld %lld %lld", count, goalSum, covered);
    lines.push_back(std::string(buf));
    std::snprintf(buf, sizeof(buf), "AVG %lld %lld", avgExp, avgInc);
    lines.push_back(std::string(buf));
    std::snprintf(buf, sizeof(buf), "MED %lld %lld", medExp, medInc);
    lines.push_back(std::string(buf));
    std::snprintf(buf, sizeof(buf), "TOP %s %lld %lld",
                  cat.c_str(), catTotal, share);
    lines.push_back(std::string(buf));
    return lines;
}
