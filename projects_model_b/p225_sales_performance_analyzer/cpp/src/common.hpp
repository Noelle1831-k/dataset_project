#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Err {
    std::string code;
    explicit Err(const std::string &value) : code(value) {}
};

constexpr int kMaxDeals = 128;
constexpr int kNameLen = 16;
constexpr i64 kMaxAmount = 9999999;
constexpr int kMaxUnits = 9999;

struct Deal {
    std::string id;
    std::string rep;
    std::string region;
    i64 amount = 0;
    int units = 0;
    std::string status = "OPEN";
};

using Fields = std::unordered_map<std::string, std::string>;

struct Snapshot {
    std::vector<Deal> deals;
    i64 revenue = 0;
    i64 units = 0;
};

std::vector<std::string> lex_tokenize(const std::string &line);
std::pair<std::string, std::vector<std::string>> lex_split(const std::vector<std::string> &tokens);
Fields lex_fields(const std::vector<std::string> &tokens);
void lex_require(const Fields &fields, const std::vector<std::string> &required);
i64 lex_int(const std::string &raw, i64 low, i64 high, const std::string &name);
std::string lex_name(const std::string &raw, const std::string &name);
std::string lex_choice(const std::string &raw, const std::vector<std::string> &allowed,
                       const std::string &name);

Deal dom_build(const Fields &fields);
Deal dom_clone(const Deal &deal);
void dom_assert_status(const Deal &deal, const std::string &expected);
int dom_region_rank(const std::string &region);
int dom_status_weight(const std::string &status);

class Registry {
public:
    void init();
    void add(const Deal &deal);
    Deal &get(const std::string &deal_id);
    Deal *find(const std::string &deal_id);
    const std::vector<Deal> &all() const;
    int size() const;
    int count_status(const std::string &status) const;
    Snapshot snapshot() const;
    void restore(const Snapshot &state);
    void credit(const Deal &deal);
    void debit(const Deal &deal);
    i64 revenue() const;
    i64 units() const;

private:
    std::unordered_map<std::string, std::size_t> index_;
    std::vector<Deal> deals_;
    i64 revenue_ = 0;
    i64 units_ = 0;
};

struct JournalEntry {
    int seq = 0;
    std::string kind;
    std::string target;
    Snapshot snapshot;
};

struct RollResult {
    Snapshot snapshot;
    int undone = 0;
    int seq = 0;
};

class JournalLog {
public:
    explicit JournalLog(int capacity = 1024);
    void init();
    JournalEntry record(const std::string &kind, const std::string &target,
                        const Snapshot &snapshot);
    int depth() const;
    int seq() const;
    int parse_depth(const Fields &fields) const;
    RollResult rollback(int steps);

private:
    std::deque<JournalEntry> entries_;
    int capacity_;
    int seq_ = 0;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::vector<std::string> register_deal(const Fields &fields);
    std::vector<std::string> close_deal(const Fields &fields);
    std::vector<std::string> refund_deal(const Fields &fields);
    std::vector<std::string> inspect_deal(const Fields &fields);
    std::vector<std::string> rollback_deals(const Fields &fields);
    Registry &registry();

private:
    std::vector<std::string> commit(const std::string &kind, const std::string &target,
                                    const Snapshot &snapshot, const std::string &line);
    Registry &registry_;
    JournalLog &journal_;
};

struct Criteria {
    std::string region;
    std::string status;
    i64 low = 0;
    i64 high = kMaxAmount;
    std::string sort_key = "id";
    bool descending = false;
    int limit = 50;
    bool has_region = false;
    bool has_status = false;
};

Criteria srch_parse(const Fields &fields);
std::vector<Deal> srch_select(const Registry &registry, const Fields &fields);

struct Row {
    std::string rep;
    i64 revenue = 0;
    int deals = 0;
};

std::vector<Row> srch_leaderboard(const Registry &registry, const Fields &fields);

std::string met_deal(const Deal &deal);
std::vector<std::string> met_report(const Registry &registry);
std::vector<std::string> met_selection(const std::vector<Deal> &deals);
std::vector<std::string> met_leaderboard(const std::vector<Row> &rows);

void reg_init(Registry &reg);
void jrn_init(JournalLog &journal);
std::vector<std::string> ops_register(OperationEngine &engine, const Fields &fields);

int run_cli();

}  // namespace engine
