#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <utility>
#include <sstream>
#include <iostream>

inline const long long MAX_CENTS = 1000000000000000LL;
inline const std::string ERR_SYNTAX = "ERR SYNTAX";
inline const std::string ERR_ARGS = "ERR ARGS";
inline const std::string ERR_DUP = "ERR DUP";
inline const std::string ERR_DOMAIN = "ERR DOMAIN";
inline const std::string ERR_MISSING = "ERR MISSING";

struct Entry {
    std::string id;
    std::string kind;
    std::string cat;
    long long cents;
};

struct LedgerAction {
    std::string op;
    std::string ident;
    Entry old;
    std::string cat;
    bool has_prev;
    long long prev;
};

struct State {
    std::map<std::string, Entry> entries;
    std::map<std::string, long long> goals;
    std::vector<LedgerAction> ledger;
};

struct CutPlan {
    bool possible;
    std::vector<Entry> chosen;
    long long acc;
    long long max_cut;
};

std::vector<std::string> tokenize(const std::string &line);
bool is_int_token(const std::string &tok);
bool to_cents(const std::string &tok, long long &out);
bool valid_cat(const std::string &cat);
bool valid_id(const std::string &ident);
bool is_command(const std::string &cmd);
bool arity_bad(const std::string &cmd, std::size_t count);

Entry *find_entry(State &state, const std::string &ident);
void add_entry(State &state, const Entry &entry);
bool remove_entry(State &state, const std::string &ident, Entry &removed);
std::vector<Entry> collect_expenses(const State &state);
std::vector<Entry> collect_incomes(const State &state);
long long expense_total(const State &state);
long long income_total(const State &state);

void record_add(State &state, const std::string &op, const std::string &ident);
void record_delete(State &state, const Entry &entry);
void record_goal(State &state, const std::string &cat, bool has_prev, long long prev);
std::string undo(State &state);

std::string do_income(State &state, const std::vector<std::string> &toks);
std::string do_expense(State &state, const std::vector<std::string> &toks);
std::string do_del(State &state, const std::vector<std::string> &toks);
std::string do_setgoal(State &state, const std::vector<std::string> &toks);

std::string do_list(State &state, const std::vector<std::string> &toks);

std::vector<Entry> rank_expenses(const std::vector<Entry> &entries);
CutPlan greedy_cut(const std::vector<Entry> &entries, long long target);
std::vector<std::pair<std::string, long long> > top_categories(
    const std::map<std::string, long long> &totals, long long n);

std::map<std::string, long long> aggregate(const std::vector<Entry> &expenses);
std::string pct(long long part, long long whole);
std::string fmt2(double value);
std::string report(State &state);
std::string suggest(State &state, const std::vector<std::string> &toks);
std::string stats(State &state);

std::string run_command(State &state, const std::string &line);

#endif
