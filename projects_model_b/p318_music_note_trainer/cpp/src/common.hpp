#pragma once

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, Syntax, NotFound, Duplicate, Journal };
enum class Mode { Note = 1, Interval = 2 };
enum class JournalKind { Create, Answer };

constexpr i64 kMinLevel = 1;
constexpr i64 kMaxLevel = 5;
constexpr i64 kMinSeed = 0;
constexpr i64 kMaxSeed = 9999;
constexpr i64 kMaxItemValue = 12;
constexpr i64 kMaxLatency = 60000;
constexpr i64 kLevelUpStreak = 3;
constexpr i64 kBaseItems = 4;

struct Exercise {
    std::string eid;
    Mode mode = Mode::Note;
    i64 level = 1;
    i64 seed = 0;
    i64 signature = 0;
    i64 attempts = 0;
    i64 correct = 0;
    i64 streak = 0;
    i64 best_streak = 0;
    i64 latency_total = 0;
    i64 level_ups = 0;
};

struct RankRow {
    i64 value = 0;
    i64 accuracy = 0;
    i64 attempts = 0;
    std::string eid;
};

struct Registry {
    std::map<std::string, Exercise> items;
    std::vector<i64> latencies;
};

struct JournalEntry {
    JournalKind kind = JournalKind::Create;
    std::string eid;
    Exercise snapshot;
    i64 latency_size = 0;
};

class JournalLog {
public:
    void record_create(const std::string& eid);
    void record_answer(const std::string& eid, const Exercise& snapshot, i64 latency_size);
    std::size_t length() const;
    i64 replay_rollback(Registry& registry, i64 steps);

private:
    std::vector<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, JournalLog& journal);
    Status register_exercise(const std::string& eid, Mode mode, i64 level, i64 seed,
                             std::vector<std::string>& out);
    Status answer(const std::string& eid, i64 value, i64 latency,
                  std::vector<std::string>& out);
    Status rollback(i64 steps, std::vector<std::string>& out);

private:
    bool apply_level_policy(Exercise& exercise) const;
    Registry& registry_;
    JournalLog& journal_;
};

Status lex_tokenize(const std::string& line, std::vector<std::string>& tokens);
Status lex_split_kv(const std::string& raw, std::string& key, std::string& value);
Status lex_parse_args(const std::vector<std::string>& tokens,
                      const std::vector<std::string>& required,
                      std::map<std::string, std::string>& out);
Status lex_decode_int(const std::string& raw, i64 low, i64 high, i64& out);
Status lex_decode_id(const std::string& raw, std::string& out);

Status dom_parse_mode(const std::string& text, Mode& out);
std::string dom_mode_label(Mode mode);
i64 dom_signature(const std::string& eid);
Exercise dom_build_exercise(const std::string& eid, Mode mode, i64 level, i64 seed);
i64 dom_expected_answer(const Exercise& exercise, i64 q);
i64 dom_accuracy_bp(i64 correct, i64 attempts);
i64 dom_item_cap(const Exercise& exercise);

Status reg_add(Registry& registry, const Exercise& exercise);
bool reg_remove(Registry& registry, const std::string& eid);
Exercise* reg_get(Registry& registry, const std::string& eid);
const Exercise* reg_get(const Registry& registry, const std::string& eid);
bool reg_has(const Registry& registry, const std::string& eid);
std::size_t reg_count(const Registry& registry);
i64 reg_total_attempts(const Registry& registry);
i64 reg_total_correct(const Registry& registry);
void reg_record_latency(Registry& registry, i64 latency);
i64 reg_latency_count(const Registry& registry);
void reg_truncate_latency(Registry& registry, i64 size);
void reg_restore(Registry& registry, const Exercise& exercise);
std::vector<std::string> reg_sorted_ids(const Registry& registry);

std::vector<Exercise> srch_filter(const Registry& registry, const std::string& mode,
                                  i64 min_level, i64 max_level);
i64 srch_metric_value(const Exercise& exercise, const std::string& by);
std::vector<RankRow> srch_leaderboard(const Registry& registry, i64 k,
                                      const std::string& by);

i64 met_mean(const std::vector<i64>& samples);
i64 met_median(const std::vector<i64>& samples);
i64 met_p90(const std::vector<i64>& samples);
std::string met_inspect_line(const Exercise& exercise);
std::string met_item_line(const Exercise& exercise);
std::string met_rank_line(i64 position, const RankRow& row);
std::string met_report_line(const Registry& registry);

}  // namespace engine
