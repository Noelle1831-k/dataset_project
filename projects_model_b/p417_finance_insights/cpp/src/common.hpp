#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, BadAmount, BadKind, NotFound, Empty };

struct Account {
    std::string account_id;
    std::string name;
    i64 income = 0;
    i64 expense = 0;
    i64 net() const { return income - expense; }
};

struct Transaction {
    std::string txn_id;
    std::string account_id;
    i64 amount = 0;
    std::string category;
    std::string kind;
    i64 delta() const { return kind == "income" ? amount : -amount; }
};

struct JournalEntry {
    std::string action;
    std::string txn_id;
    Transaction txn;
    i64 old_amount = 0;
    std::string old_category;
};

bool tokenize(const std::string& line, std::string& command, std::vector<std::string>& args);
bool parse_integer(const std::string& text, i64 low, i64 high, i64& value);
bool valid_ident(const std::string& text, size_t limit = 24);
bool valid_label(const std::string& text, size_t limit = 24);
std::string normalize_kind(const std::string& text);
bool command_arity(const std::string& command, size_t count);

Status build_account(const std::string& id, const std::string& name, Account& out);
Status build_transaction(const std::string& id, const std::string& account,
                         const std::string& amount_text, const std::string& category,
                         const std::string& kind_text, Transaction& out);

class Registry {
public:
    bool add_account(const Account& account);
    bool drop_account(const std::string& account_id);
    Account* account(const std::string& account_id);
    Transaction* transaction(const std::string& txn_id);
    bool add_transaction(const Transaction& txn);
    bool remove_transaction(const std::string& txn_id, Transaction& removed);
    bool revise_transaction(const std::string& txn_id, i64 amount, const std::string& category);
    std::vector<Transaction> txns_for(const std::string& account_id) const;
    std::vector<Account> all_accounts() const;
private:
    void apply_totals(Account& account, const std::string& kind, i64 amount, int sign);
    std::unordered_map<std::string, Account> accounts_;
    std::unordered_map<std::string, Transaction> transactions_;
};

class Journal {
public:
    void record_account(const std::string& id);
    void record_record(const std::string& id);
    void record_update(const std::string& id, i64 amount, const std::string& category);
    void record_remove(const Transaction& txn);
    int depth() const;
    int rollback(Registry& registry, int steps);
private:
    std::vector<JournalEntry> entries_;
};

std::vector<Transaction> filter_transactions(const std::vector<Transaction>& rows,
                                             const std::string& kind, i64 low, i64 high);
std::vector<Account> rank_accounts(const std::vector<Account>& accounts, size_t limit);
std::vector<std::string> render_filter(const std::vector<Transaction>& rows);
i64 median_amount(const std::vector<Transaction>& rows);
std::string top_category(const std::vector<Transaction>& rows);
i64 savings_bps(const Account& account);
std::string render_report(const Account& account, const std::vector<Transaction>& rows);
std::vector<std::string> render_rankings(const std::vector<Account>& accounts);

class OperationEngine {
public:
    explicit OperationEngine(Registry& registry) : registry_(registry) {}
    std::vector<std::string> account(const std::vector<std::string>& args);
    std::vector<std::string> record(const std::vector<std::string>& args);
    std::vector<std::string> update(const std::vector<std::string>& args);
    std::vector<std::string> remove(const std::vector<std::string>& args);
    std::vector<std::string> rollback(const std::vector<std::string>& args);
    std::vector<std::string> filter(const std::vector<std::string>& args);
    std::vector<std::string> report(const std::vector<std::string>& args);
private:
    Registry& registry_;
    Journal journal_;
};
}  // namespace engine
