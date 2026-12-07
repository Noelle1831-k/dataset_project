#include "common.hpp"
using namespace std;
using namespace engine;

static i64 trunc_div(i64 numerator, i64 denominator) {
    if (denominator == 0) return 0;
    i64 magnitude = (numerator < 0 ? -numerator : numerator) /
                    (denominator < 0 ? -denominator : denominator);
    return numerator < 0 ? -magnitude : magnitude;
}

i64 engine::median_amount(const vector<Transaction>& rows) {
    vector<i64> values;
    for (const Transaction& txn : rows) values.push_back(txn.amount);
    sort(values.begin(), values.end());
    size_t count = values.size();
    if (count == 0) return 0;
    if (count % 2 == 1) return values[count / 2];
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

string engine::top_category(const vector<Transaction>& rows) {
    map<string, i64> totals;
    for (const Transaction& txn : rows) totals[txn.category] += txn.amount;
    string best = "-";
    i64 best_total = -1;
    for (const auto& item : totals) {
        if (item.second > best_total ||
            (item.second == best_total && item.first < best)) {
            best = item.first;
            best_total = item.second;
        }
    }
    return best;
}

i64 engine::savings_bps(const Account& account) {
    if (account.income == 0) return 0;
    return trunc_div(account.net() * 10000, account.income);
}

string engine::render_report(const Account& account, const vector<Transaction>& rows) {
    return "OK REPORT " + account.account_id + " " + to_string(account.income) + " " +
           to_string(account.expense) + " " + to_string(account.net()) + " " +
           to_string(rows.size()) + " " + to_string(median_amount(rows)) + " " +
           to_string(savings_bps(account)) + " " + top_category(rows);
}

vector<string> engine::render_rankings(const vector<Account>& accounts) {
    vector<string> lines;
    lines.push_back("OK TOP " + to_string(accounts.size()));
    for (size_t i = 0; i < accounts.size(); ++i) {
        const Account& item = accounts[i];
        lines.push_back("RANK " + to_string(i + 1) + " " + item.account_id + " " +
                        to_string(item.net()) + " " + to_string(item.income) + " " +
                        to_string(item.expense));
    }
    return lines;
}
