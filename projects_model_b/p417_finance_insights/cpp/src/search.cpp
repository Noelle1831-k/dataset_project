#include "common.hpp"
using namespace std;
using namespace engine;

vector<Transaction> engine::filter_transactions(const vector<Transaction>& rows,
                                                const string& kind, i64 low, i64 high) {
    vector<Transaction> selected;
    for (const Transaction& txn : rows) {
        if (kind != "all" && txn.kind != kind) continue;
        if (txn.amount < low || txn.amount > high) continue;
        selected.push_back(txn);
    }
    sort(selected.begin(), selected.end(), [](const Transaction& a, const Transaction& b) {
        if (a.amount != b.amount) return a.amount > b.amount;
        return a.txn_id < b.txn_id;
    });
    return selected;
}

vector<Account> engine::rank_accounts(const vector<Account>& accounts, size_t limit) {
    vector<Account> ordered = accounts;
    sort(ordered.begin(), ordered.end(), [](const Account& a, const Account& b) {
        if (a.net() != b.net()) return a.net() > b.net();
        return a.account_id < b.account_id;
    });
    if (ordered.size() > limit) ordered.resize(limit);
    return ordered;
}

vector<string> engine::render_filter(const vector<Transaction>& rows) {
    vector<string> lines;
    lines.push_back("OK FILTER " + to_string(rows.size()));
    for (const Transaction& txn : rows) {
        lines.push_back("TX " + txn.txn_id + " " + txn.account_id + " " + txn.kind + " " +
                        to_string(txn.amount) + " " + txn.category + " " + to_string(txn.delta()));
    }
    return lines;
}
