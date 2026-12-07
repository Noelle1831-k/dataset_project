#include "app.hpp"

using namespace std;

static map<string, long long> spendMap(const Store &s) {
    map<string, long long> spend;
    map<string, Entity>::const_iterator it = s.items.begin();
    for (; it != s.items.end(); ++it) {
        if (it->second.kind == "exp") {
            spend[it->second.cat] += it->second.amount;
        }
    }
    return spend;
}

static long long lowerMedian(vector<long long> amounts) {
    if (amounts.empty()) {
        return 0;
    }
    sort(amounts.begin(), amounts.end());
    return amounts[(amounts.size() - 1) / 2];
}

static int overspent(const Store &s, const map<string, long long> &spend) {
    int count = 0;
    map<string, long long>::const_iterator it = spend.begin();
    for (; it != spend.end(); ++it) {
        long long cap = limitOf(s, it->first);
        if (cap > 0 && it->second > cap) {
            count += 1;
        }
    }
    return count;
}

vector<string> reportLines(Store &s) {
    long long income = 0;
    long long expense = 0;
    long long rows = 0;
    vector<long long> amounts;
    map<string, Entity>::const_iterator it = s.items.begin();
    for (; it != s.items.end(); ++it) {
        rows += 1;
        if (it->second.kind == "inc") {
            income += it->second.amount;
        } else {
            expense += it->second.amount;
            amounts.push_back(it->second.amount);
        }
    }
    map<string, long long> spend = spendMap(s);
    long long avg = amounts.empty() ? 0 : expense / (long long)amounts.size();
    long long maximum = 0;
    long long minimum = 0;
    if (!amounts.empty()) {
        maximum = amounts[0];
        minimum = amounts[0];
        for (size_t i = 1; i < amounts.size(); i += 1) {
            if (amounts[i] > maximum) {
                maximum = amounts[i];
            }
            if (amounts[i] < minimum) {
                minimum = amounts[i];
            }
        }
    }
    vector<string> lines;
    lines.push_back("INC " + to_string(income));
    lines.push_back("EXP " + to_string(expense));
    lines.push_back("NET " + to_string(income - expense));
    lines.push_back("CNT " + to_string(rows));
    lines.push_back("AVG " + to_string(avg));
    lines.push_back("MED " + to_string(lowerMedian(amounts)));
    lines.push_back("MAX " + to_string(maximum));
    lines.push_back("MIN " + to_string(minimum));
    lines.push_back("CATS " + to_string(spend.size()));
    lines.push_back("OVER " + to_string(overspent(s, spend)));
    return lines;
}
