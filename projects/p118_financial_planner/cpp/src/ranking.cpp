#include "app.hpp"
using namespace std;

namespace planner {
map<string, long long> spentByCategory(const State &state) {
    map<string, long long> spends;
    for (size_t i = 0; i < state.txns.size(); i++) {
        const Txn &row = state.txns[i];
        if (row.kind != "EX") {
            continue;
        }
        spends[row.cat] += row.amount;
    }
    return spends;
}

vector<pair<string, long long> > topCategories(const State &state, int count) {
    map<string, long long> spends = spentByCategory(state);
    vector<pair<string, long long> > items;
    for (map<string, long long>::const_iterator it = spends.begin(); it != spends.end(); ++it) {
        items.push_back(*it);
    }
    sort(items.begin(), items.end(), [](const pair<string, long long> &left,
                                        const pair<string, long long> &right) {
        if (left.second != right.second) {
            return left.second > right.second;
        }
        return left.first < right.first;
    });
    if (static_cast<int>(items.size()) > count) {
        items.resize(count);
    }
    return items;
}

long long basisPoints(long long spent, long long limit) {
    if (limit <= 0) {
        return -1;
    }
    return spent * 10000LL / limit;
}

string budgetStatus(long long spent, long long limit) {
    if (limit <= 0) {
        return "NONE";
    }
    if (spent > limit) {
        return "OVER";
    }
    if (spent * 10000LL >= limit * 9000LL) {
        return "WATCH";
    }
    return "OK";
}
}
