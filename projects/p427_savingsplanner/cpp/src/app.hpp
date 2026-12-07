#ifndef SAVINGSPLANNER_APP_HPP
#define SAVINGSPLANNER_APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <map>
#include <string>
#include <vector>

const int MAX_ACCOUNTS = 256;
const int MAX_HISTORY = 200;
const int MAX_TOKEN = 32;
const int PROGRESS_CAP = 10000;
const long long MONEY_LIMIT = 100000000000LL;
const long long INT_LIMIT = 9000000000000000LL;

struct ParseResult {
    bool ok;
    long long value;
};

struct Account {
    std::string id;
    std::string name;
    long long balance;
    long long target;
};

struct UndoRecord {
    std::string kind;
    std::string id;
    bool existed;
    Account prior;
};

class Store {
public:
    std::map<std::string, Account> accounts;
    long long op_count;
    Store();
    int count() const;
    bool has(const std::string &id) const;
    Account *get(const std::string &id);
    void add(const Account &acc);
    void remove(const std::string &id);
    bool is_full() const;
    std::vector<Account *> snapshot();
    void totals(long long &balance, long long &target) const;
    std::vector<long long> balances() const;
};

class History {
public:
    std::vector<UndoRecord> records;
    History();
    int depth() const;
    void push(const UndoRecord &record);
    bool pop(UndoRecord &out);
};

std::vector<std::string> tokenize(const std::string &line);
ParseResult parse_integer(const std::string &text);
ParseResult parse_positive(const std::string &text);
bool valid_id(const std::string &text);
bool valid_name(const std::string &text);
Account make_account(const std::string &id, const std::string &name, long long target);
UndoRecord make_record(const std::string &kind, const std::string &id, bool existed, const Account *acc);

std::vector<std::string> open_account(Store &store, History &hist, const std::string &id,
                                      const std::string &name, long long target);
std::vector<std::string> deposit(Store &store, History &hist, const std::string &id, long long amount);
std::vector<std::string> withdraw(Store &store, History &hist, const std::string &id, long long amount);
std::vector<std::string> set_goal(Store &store, History &hist, const std::string &id, long long target);
std::vector<std::string> undo_last(Store &store, History &hist);

std::vector<std::string> query_accounts(Store &store, const std::string &prefix);
std::vector<std::string> render_top(Store &store, long long limit);
long long progress_bps(long long balance, long long target);
std::vector<std::string> report_lines(Store &store);
std::vector<std::string> stats_lines(Store &store);
std::vector<std::string> dispatch(Store &store, History &hist, const std::string &cmd,
                                  const std::vector<std::string> &args);
std::vector<std::string> run(std::vector<std::string> &lines);

#endif
