#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

constexpr int MAX_LINE = 512;
constexpr int MAX_ID_LEN = 12;
constexpr int MAX_TOKEN_LEN = 16;
constexpr i64 INT_MAG_LIMIT = 999999;
constexpr int JOURNAL_CAPACITY = 128;

struct Match {
    std::string id;
    std::string sport;
    std::string home;
    std::string away;
    bool recorded = false;
    i64 goals = 0;
    i64 assists = 0;
    i64 minutes = 0;
};

struct Snapshot {
    std::string id;
    bool present = false;
    Match record;
};

struct Registry {
    std::unordered_map<std::string, Match> items;
    i64 registrations = 0;
    i64 mutations = 0;

    void add(const Match& match);
    Match* get(const std::string& match_id);
    const Match* get(const std::string& match_id) const;
    bool has(const std::string& match_id) const;
    bool remove(const std::string& match_id);
    i64 count() const;
    i64 recorded_count() const;
    i64 pending_count() const;
    std::vector<std::string> ids() const;
    std::vector<Match> all_matches() const;
    Snapshot snapshot_of(const std::string& match_id) const;
    void restore(const Snapshot& snapshot);
};

struct Journal {
    std::vector<Snapshot> entries;
    i64 rollback_ops = 0;

    void push(const Snapshot& snapshot);
    i64 size() const;
    void clear();
    std::string rollback(Registry& reg, i64 n);
};

struct Query {
    std::string status = "all";
    std::string sort = "score";
    std::string order = "desc";
    bool has_sport = false;
    std::string sport;
    bool has_min_goals = false;
    bool has_max_goals = false;
    bool has_min_score = false;
    bool has_max_score = false;
    i64 min_goals = 0;
    i64 max_goals = 0;
    i64 min_score = 0;
    i64 max_score = 0;
    i64 limit = 20;
};

struct Stats {
    std::vector<i64> scores;
    i64 total = 0;
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 maximum = 0;
    i64 minimum = 0;
    i64 outliers = 0;
};

struct ParsedLine {
    bool ok = false;
    std::vector<std::string> tokens;
    std::string error;
};

struct Pairs {
    bool ok = false;
    std::map<std::string, std::string> values;
    std::string error;
};

struct Result {
    bool ok = false;
    std::vector<std::string> lines;
};

Result fail(const std::string& code);
Result success(std::vector<std::string> lines);

ParsedLine tokenize(const std::string& line);
Pairs parse_pairs(const std::vector<std::string>& tokens);
bool decode_int(const std::string& text, i64& out);
bool valid_id(const std::string& text);
bool valid_word(const std::string& text);
std::string normalize_id(const std::string& text);
std::string normalize_word(const std::string& text);
std::string command_of(const std::vector<std::string>& tokens);
std::string reject_unknown_keys(const std::map<std::string, std::string>& values,
                                const std::vector<std::string>& allowed);

Match build_match(const std::string& match_id, const std::string& sport,
                  const std::string& home, const std::string& away);
bool is_recorded(const Match& match);
i64 performance_score(const Match& match);
std::string status_text(const Match& match);
std::string verdict_for(i64 score, bool recorded);
i64 field_value(const Match& match, const std::string& field);
i64 metric_limit(const std::string& field);
bool apply_metric(Match& match, const std::string& field, i64 value);
const std::vector<std::string>& metric_fields();
std::string render_metric(const Match& match, const std::string& field);
std::string render_score(const Match& match);

Result op_register(Registry& reg, Journal& jrn, const Pairs& pairs);
Result op_record(Registry& reg, Journal& jrn, const Pairs& pairs);
Result op_update(Registry& reg, Journal& jrn, const Pairs& pairs);
Result op_remove(Registry& reg, Journal& jrn, const Pairs& pairs);

Query parse_query(const Pairs& pairs, bool& ok, std::string& error);
bool matches_query(const Match& match, const Query& query);
int compare_matches(const Match& left, const Match& right,
                    const std::string& field, const std::string& order);
std::vector<Match> select_matches(const Registry& reg, const Query& query);
std::string render_row(const Match& match);
Result run_filter(Registry& reg, Journal& jrn, const Pairs& pairs);

i64 median_of(std::vector<i64> values);
i64 p90_of(std::vector<i64> values);
Stats summarize(const Registry& reg);
std::vector<std::string> sports_rollup(const Registry& reg);
Result report_all(const Registry& reg);
Result report_match(const Registry& reg, const Match& match);

Result handle_rollback(const std::vector<std::string>& tokens, Registry& reg, Journal& jrn);
Result handle_report(const Pairs& pairs, const Registry& reg);
Result execute(const std::vector<std::string>& tokens, Registry& reg, Journal& jrn);
std::vector<std::string> run(const std::string& input);
int main_loop();

}  // namespace engine

#endif
