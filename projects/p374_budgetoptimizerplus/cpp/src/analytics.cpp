#include "app.hpp"

#include <algorithm>
#include <tuple>

using namespace std;

struct Stats {
    long long count;
    long long total;
    long long average;
    long long middle;
    long long high;
    long long low;
};

static Stats computeStats(State &state) {
    vector<long long> amounts;
    long long total = 0;
    for (const pair<const int, Expense> &entry : state.expenses) {
        amounts.push_back(entry.second.amount);
        total += entry.second.amount;
    }
    Stats stats{0, 0, 0, 0, 0, 0};
    if (amounts.empty()) {
        return stats;
    }
    sort(amounts.begin(), amounts.end());
    stats.count = static_cast<long long>(amounts.size());
    stats.total = total;
    stats.average = total / stats.count;
    if (stats.count % 2 == 0) {
        size_t upper = static_cast<size_t>(stats.count / 2);
        stats.middle = (amounts[upper - 1] + amounts[upper]) / 2;
    } else {
        stats.middle = amounts[static_cast<size_t>(stats.count / 2)];
    }
    stats.high = amounts.back();
    stats.low = amounts.front();
    return stats;
}

vector<string> reportStats(State &state) {
    Stats stats = computeStats(state);
    vector<string> lines;
    lines.push_back("STATS " + to_string(stats.count) + " " + to_string(stats.total) + " "
                    + to_string(stats.average) + " " + to_string(stats.middle) + " "
                    + to_string(stats.high) + " " + to_string(stats.low));
    lines.push_back("REMAIN " + to_string(state.balance) + " " + to_string(state.remaining()));
    int over = 0;
    for (const pair<const string, long long> &entry : state.budgets) {
        if (state.categorySpend(entry.first) > entry.second) {
            over += 1;
        }
    }
    lines.push_back("BUDGETS " + to_string(state.budgets.size()) + " " + to_string(over));
    return lines;
}

static long long goalPct(const Goal &goal) {
    long long pct = goal.saved * 10000 / goal.target;
    if (pct > 10000) {
        pct = 10000;
    }
    return pct;
}

vector<string> reportGoals(State &state) {
    vector<Goal> rows;
    for (const pair<const int, Goal> &entry : state.goals) {
        rows.push_back(entry.second);
    }
    sort(rows.begin(), rows.end(), [](const Goal &a, const Goal &b) {
        long long left = a.saved * a.target;
        long long right = b.saved * b.target;
        if (left != right) {
            return left > right;
        }
        return a.gid < b.gid;
    });
    vector<string> lines;
    long long savedSum = 0;
    long long targetSum = 0;
    for (const Goal &goal : rows) {
        long long monthsLeft;
        if (goal.saved >= goal.target) {
            monthsLeft = 0;
        } else {
            monthsLeft = (goal.target - goal.saved + goal.monthly - 1) / goal.monthly;
        }
        lines.push_back("G " + to_string(goal.gid) + " " + to_string(goal.saved) + " "
                        + to_string(goal.target) + " " + to_string(goalPct(goal)) + " "
                        + to_string(monthsLeft));
        savedSum += goal.saved;
        targetSum += goal.target;
    }
    lines.push_back("SUM " + to_string(rows.size()) + " " + to_string(savedSum) + " "
                    + to_string(targetSum));
    return lines;
}

vector<string> reportRec(State &state) {
    vector<tuple<string, long long, long long>> rows;
    for (const pair<const string, long long> &entry : state.budgets) {
        long long spend = state.categorySpend(entry.first);
        if (spend > entry.second) {
            rows.push_back(make_tuple(entry.first, spend - entry.second, entry.second));
        }
    }
    sort(rows.begin(), rows.end(), [](const tuple<string, long long, long long> &a,
                                      const tuple<string, long long, long long> &b) {
        if (get<1>(a) != get<1>(b)) {
            return get<1>(a) > get<1>(b);
        }
        return get<0>(a) < get<0>(b);
    });
    vector<string> lines;
    long long potential = 0;
    long long shown = 0;
    for (const tuple<string, long long, long long> &row : rows) {
        potential += get<1>(row);
        if (shown < 3) {
            lines.push_back("REC " + to_string(shown + 1) + " " + get<0>(row) + " "
                            + to_string(get<1>(row)) + " " + to_string(get<2>(row)));
            shown += 1;
        }
    }
    lines.push_back("POTENTIAL " + to_string(potential));
    return lines;
}
