#include "app.hpp"

Store::Store() {
    op_count = 0;
}

int Store::count() const {
    return static_cast<int>(accounts.size());
}

bool Store::has(const std::string &id) const {
    return accounts.find(id) != accounts.end();
}

Account *Store::get(const std::string &id) {
    std::map<std::string, Account>::iterator it = accounts.find(id);
    if (it == accounts.end()) {
        return NULL;
    }
    return &it->second;
}

void Store::add(const Account &acc) {
    accounts[acc.id] = acc;
}

void Store::remove(const std::string &id) {
    accounts.erase(id);
}

bool Store::is_full() const {
    return static_cast<int>(accounts.size()) >= MAX_ACCOUNTS;
}

std::vector<Account *> Store::snapshot() {
    std::vector<Account *> rows;
    std::map<std::string, Account>::iterator it = accounts.begin();
    while (it != accounts.end()) {
        rows.push_back(&it->second);
        ++it;
    }
    return rows;
}

void Store::totals(long long &balance, long long &target) const {
    balance = 0;
    target = 0;
    std::map<std::string, Account>::const_iterator it = accounts.begin();
    while (it != accounts.end()) {
        balance += it->second.balance;
        target += it->second.target;
        ++it;
    }
}

std::vector<long long> Store::balances() const {
    std::vector<long long> values;
    std::map<std::string, Account>::const_iterator it = accounts.begin();
    while (it != accounts.end()) {
        values.push_back(it->second.balance);
        ++it;
    }
    std::sort(values.begin(), values.end());
    return values;
}

Account make_account(const std::string &id, const std::string &name, long long target) {
    Account acc;
    acc.id = id;
    acc.name = name;
    acc.balance = 0;
    acc.target = target;
    return acc;
}
