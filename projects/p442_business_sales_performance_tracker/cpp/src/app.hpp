#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

const int IDENT_MAX = 24;
const long long AMOUNT_MAX = 100000000LL;
const int UNITS_MAX = 100000;
const long long GOAL_MAX = 100000000LL;
const int MONTH_MIN = 1;
const int MONTH_MAX = 12;
const int MAX_SALES = 1000;
const int MAX_HISTORY = 512;

struct Sale {
    std::string id;
    std::string rep;
    std::string region;
    long long amount;
    int units;
    int month;
};

struct Goal {
    std::string rep;
    long long target;
};

struct HistEntry {
    int seq;
    std::string kind;
    std::string key;
    Sale before;
    long long prev_target;
    bool has_before;
    bool had_goal;
};

struct Ledger {
    std::vector<Sale> sales;
    std::vector<Goal> goals;
    std::vector<HistEntry> history;
    int seq;
};

struct RepAgg {
    std::string rep;
    long long amount;
    int units;
};

struct RankRow {
    int pos;
    std::string rep;
    long long amount;
    int units;
    long long bp;
};

struct HistView {
    int seq;
    std::string kind;
    std::string key;
};

std::vector<std::string> split_tokens(const std::string &line);
bool is_ident(const std::string &tok);
bool parse_int(const std::string &tok, long long &value);
std::string check_ident(const std::string &tok, std::string &value);
std::string check_amount(const std::string &tok, long long high, long long &value);
std::string check_units(const std::string &tok, int &value);
std::string check_month(const std::string &tok, bool allow_zero, int &value);
int arity(const std::vector<std::string> &tokens);

Sale *find_sale(Ledger &ledger, const std::string &sid);
bool insert_sale(Ledger &ledger, const Sale &rec);
bool erase_sale(Ledger &ledger, const std::string &sid, Sale &out);
int sale_count(const Ledger &ledger);
bool get_goal(const Ledger &ledger, const std::string &rep, long long &target);
bool has_goal(const Ledger &ledger, const std::string &rep);
void set_goal(Ledger &ledger, const std::string &rep, long long target);
void drop_goal(Ledger &ledger, const std::string &rep);
int next_seq(Ledger &ledger);

std::string do_add(Ledger &ledger, const std::vector<std::string> &tokens);
std::string do_update(Ledger &ledger, const std::vector<std::string> &tokens);
std::string do_del(Ledger &ledger, const std::vector<std::string> &tokens);
std::string do_goal(Ledger &ledger, const std::vector<std::string> &tokens);

void record(Ledger &ledger, const std::string &kind, const std::string &key,
            const Sale *before, long long prev_target, bool had_goal);
bool undo_last(Ledger &ledger, std::string &kind, std::string &key);
std::vector<HistView> recent(const Ledger &ledger, int limit);

bool matches(const Sale &rec, const std::string &rep, int month,
             const std::string &region);
std::vector<const Sale *> select_rows(const Ledger &ledger,
                                      const std::string &rep, int month,
                                      const std::string &region);
std::string format_row(const Sale &rec);
std::string run_query(const Ledger &ledger, const std::vector<std::string> &tokens);

std::vector<RepAgg> aggregate(const Ledger &ledger, int month);
long long ratio_bp(long long achieved, long long target, bool has_target);
std::vector<RankRow> rank_rows(const Ledger &ledger,
                               const std::vector<RepAgg> &totals, int limit);
std::string format_rank(const RankRow &row);
std::string run_rank(const Ledger &ledger, const std::vector<std::string> &tokens);

long long median_cents(std::vector<long long> amounts);
std::string top_region(const std::vector<RepAgg> &region_totals);
int outlier_count(const std::vector<long long> &amounts, long long mean);
std::string run_stats(const Ledger &ledger, const std::vector<std::string> &tokens);

std::string run_history(const Ledger &ledger, const std::vector<std::string> &tokens);
std::string run_undo(Ledger &ledger, const std::vector<std::string> &tokens);
std::string dispatch(Ledger &ledger, const std::vector<std::string> &tokens);
std::string execute(const std::string &text, Ledger &ledger);

#endif
