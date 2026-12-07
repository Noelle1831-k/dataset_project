#include "common.hpp"
using namespace std;
using namespace engine;

void Registry::apply_totals(Account& owner, const string& kind, i64 amount, int sign) {
    if (kind == "income") owner.income += sign * amount;
    else owner.expense += sign * amount;
}

bool Registry::add_account(const Account& item) {
    if (accounts_.find(item.account_id) != accounts_.end()) return false;
    accounts_.emplace(item.account_id, item);
    return true;
}

bool Registry::drop_account(const string& id) { return accounts_.erase(id) > 0; }

Account* Registry::account(const string& id) {
    auto it = accounts_.find(id);
    return it == accounts_.end() ? nullptr : &it->second;
}

Transaction* Registry::transaction(const string& id) {
    auto it = transactions_.find(id);
    return it == transactions_.end() ? nullptr : &it->second;
}

bool Registry::add_transaction(const Transaction& txn) {
    Account* owner = account(txn.account_id);
    if (owner == nullptr || transactions_.find(txn.txn_id) != transactions_.end()) return false;
    transactions_.emplace(txn.txn_id, txn);
    apply_totals(*owner, txn.kind, txn.amount, 1);
    return true;
}

bool Registry::remove_transaction(const string& id, Transaction& removed) {
    auto it = transactions_.find(id);
    if (it == transactions_.end()) return false;
    removed = it->second;
    Account* owner = account(removed.account_id);
    apply_totals(*owner, removed.kind, removed.amount, -1);
    transactions_.erase(it);
    return true;
}

bool Registry::revise_transaction(const string& id, i64 amount, const string& category) {
    Transaction* txn = transaction(id);
    if (txn == nullptr) return false;
    Account* owner = account(txn->account_id);
    apply_totals(*owner, txn->kind, txn->amount, -1);
    txn->amount = amount;
    txn->category = category;
    apply_totals(*owner, txn->kind, amount, 1);
    return true;
}

vector<Transaction> Registry::txns_for(const string& account_id) const {
    vector<Transaction> rows;
    for (const auto& item : transactions_) {
        if (item.second.account_id == account_id) rows.push_back(item.second);
    }
    return rows;
}

vector<Account> Registry::all_accounts() const {
    vector<Account> rows;
    for (const auto& item : accounts_) rows.push_back(item.second);
    return rows;
}
