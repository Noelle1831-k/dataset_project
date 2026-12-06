#include "app.hpp"

#include <algorithm>
#include <tuple>

using namespace std;

vector<string> reportRank(State &state, const vector<string> &args) {
    if (args.size() != 1) {
        return {"ERR ARGS"};
    }
    if (!isDigits(args[0])) {
        return {"ERR ARG"};
    }
    long long limit = 0;
    if (!parseBounded(args[0], 1000, limit) || limit == 0) {
        return {"ERR RANGE"};
    }
    map<string, long long> totals;
    map<string, int> counts;
    for (const pair<const int, Expense> &entry : state.expenses) {
        const Expense &expense = entry.second;
        if (totals.find(expense.category) != totals.end()) {
            totals[expense.category] += expense.amount;
            counts[expense.category] += 1;
        } else {
            totals[expense.category] = expense.amount;
            counts[expense.category] = 1;
        }
    }
    vector<tuple<string, long long, int>> rows;
    for (const pair<const string, long long> &entry : totals) {
        rows.push_back(make_tuple(entry.first, entry.second, counts[entry.first]));
    }
    sort(rows.begin(), rows.end(), [](const tuple<string, long long, int> &a,
                                      const tuple<string, long long, int> &b) {
        if (get<1>(a) != get<1>(b)) {
            return get<1>(a) > get<1>(b);
        }
        return get<0>(a) < get<0>(b);
    });
    long long shown = static_cast<long long>(rows.size()) < limit
        ? static_cast<long long>(rows.size()) : limit;
    vector<string> lines;
    long long position = 0;
    while (position < shown) {
        const tuple<string, long long, int> &row = rows[position];
        lines.push_back("R " + to_string(position + 1) + " " + get<0>(row) + " "
                        + to_string(get<1>(row)) + " " + to_string(get<2>(row)));
        position += 1;
    }
    lines.push_back("END " + to_string(shown));
    return lines;
}
