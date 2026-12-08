#ifndef COMMON_HPP
#define COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

constexpr i64 VALUE_LIMIT = 1000000000000000LL;
constexpr i64 BP_LIMIT = 10000;
constexpr i64 PCT_BASE = 1000000;
constexpr i64 MANTISSA_LIMIT = 1000000000;
constexpr i64 EXP_LIMIT = 9;
constexpr std::size_t MAX_TOKEN_LEN = 96;
constexpr std::size_t JOURNAL_CAPACITY = 64;
constexpr i64 LEADERBOARD_CAP = 20;

inline const std::string STATUS_ACTIVE = "ACTIVE";
inline const std::string STATUS_ARCHIVED = "ARCHIVED";
inline const std::string SCOPE_ALL = "ALL";
inline const std::vector<std::string> KINDS = {"RAW", "SCI", "CONV", "PCT"};
inline const std::vector<std::string> STATUSES = {STATUS_ACTIVE, STATUS_ARCHIVED};
inline const std::vector<std::string> FIELDS = {"name", "kind", "status", "value"};
inline const std::vector<std::string> COMPARATORS = {"EQ", "NE", "LT", "LE", "GT", "GE"};

struct Record {
    i64 rid = 0;
    std::string name;
    std::string kind;
    i64 value = 0;
    std::string status = STATUS_ACTIVE;
    i64 ops = 0;
    i64 rev = 1;
};

struct JournalEntry {
    i64 rid = 0;
    bool existed = false;
    Record image;
};

/* lexer.cpp */
Status lex_tokenize(const std::string &line, std::vector<std::string> &out);
bool lex_is_int(const std::string &token);
bool lex_parse_int(const std::string &token, i64 limit, i64 &value);
bool lex_parse_uint(const std::string &token, i64 limit, i64 &value);
bool lex_valid_name(const std::string &token);
bool lex_valid_kind(const std::string &token);
bool lex_split_pair(const std::string &token, std::string &left, std::string &right);

/* domain.cpp */
i64 dom_trunc_div(i64 numerator, i64 denominator);
bool dom_calc_sci(i64 mantissa, i64 exponent, i64 &value);
bool dom_calc_pct(i64 basis_points, i64 &value);
bool dom_calc_unit(i64 amount, const std::string &unit, i64 &value);
Record dom_make_record(i64 rid, const std::string &name, const std::string &kind, i64 value);
Record dom_snapshot(const Record &record);
Record dom_restore(const Record &image);
void dom_touch(Record &record);
std::vector<std::string> out_ok(const std::vector<std::string> &lines);
std::vector<std::string> out_err(const std::string &code);
bool dom_is_status(const std::string &status);

/* registry.cpp */
class Registry {
public:
    Registry();
    i64 allocate();
    Record *get(i64 rid);
    const Record *get(i64 rid) const;
    Record *find(const std::string &name);
    void insert(const Record &record);
    bool drop(i64 rid);
    void rename(Record &record, const std::string &new_name);
    std::vector<Record> records() const;
    std::vector<Record> active() const;
    i64 count(const std::string &status) const;
    void totals(i64 &live, i64 &archived, i64 &issued) const;

private:
    std::map<i64, Record> by_id_;
    std::unordered_map<std::string, i64> by_name_;
    i64 issued_ = 0;
};

/* journal.cpp */
class Journal {
public:
    explicit Journal(std::size_t capacity = JOURNAL_CAPACITY);
    int push(i64 rid, bool existed, const Record &image);
    std::size_t depth() const;
    std::vector<JournalEntry> pop(std::size_t count);
    void clear();

private:
    std::deque<JournalEntry> entries_;
    std::size_t capacity_;
};

/* ops.cpp */
class Operations {
public:
    Operations();
    std::vector<std::string> handle_register(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_update(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_remove(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_rollback(const std::vector<std::string> &tokens);
    Registry &registry();
    Journal &journal();

private:
    bool decode_sci(const std::string &token, i64 &value);
    void apply_field(Record &record, const std::string &field, i64 value,
                     const std::string &text);

    Registry registry_;
    Journal journal_;
};

/* search.cpp */
bool srch_compare(const std::string &op, i64 left, i64 right);
std::vector<Record> srch_rank(std::vector<Record> records);
std::vector<Record> srch_filter(const Registry &registry, const std::string &kind,
                               const std::string &status, const std::string &op,
                               i64 target);
std::vector<std::pair<i64, Record>> srch_leaderboard(const Registry &registry, i64 limit,
                                                     const std::string &kind);
std::vector<std::string> srch_render_filter(const std::vector<Record> &records);
std::vector<std::string> srch_render_leaderboard(
    const std::vector<std::pair<i64, Record>> &rows);
i64 srch_kind_total(const Registry &registry, const std::string &kind);
bool srch_is_kind(const std::string &token);

/* metrics.cpp */
class MetricsCalculator {
public:
    explicit MetricsCalculator(const Registry &registry);
    std::vector<i64> collect(const std::string &kind) const;
    i64 mean(const std::vector<i64> &values) const;
    i64 median(const std::vector<i64> &values) const;
    i64 percentile(const std::vector<i64> &values, i64 pct) const;
    i64 deviation(const std::vector<i64> &values, i64 center) const;
    i64 outliers(const std::vector<i64> &values, i64 center, i64 spread) const;
    std::vector<std::string> report(const std::string &kind) const;

private:
    const Registry &registry_;
};

std::vector<std::string> met_render_inspect(const Record *record);

/* main.cpp */
class CalculatorCli {
public:
    CalculatorCli();
    bool dispatch(const std::vector<std::string> &tokens, std::vector<std::string> &out);
    std::vector<std::string> handle_filter(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_leaderboard(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_report(const std::vector<std::string> &tokens);
    std::vector<std::string> handle_inspect(const std::vector<std::string> &tokens);

private:
    Operations engine_;
    MetricsCalculator metrics_;
};


}  // namespace engine

#endif
