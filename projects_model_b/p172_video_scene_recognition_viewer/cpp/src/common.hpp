#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

namespace engine {
using i64 = long long;

constexpr i64 MIN_START = 0;
constexpr i64 MAX_END = 1000000000LL;
constexpr i64 MIN_SCORE = 0;
constexpr i64 MAX_SCORE = 10000;
constexpr i64 OUTLIER_DISTANCE = 2000;

enum class Status { Ok, Syntax, BadArg, Duplicate, NotFound, Range, Empty, Command };

struct Scene {
    std::string ident;
    i64 start = 0;
    i64 end = 0;
    i64 score = 0;
    std::string label;
    i64 duration() const { return end - start; }
};

struct SceneRecord {
    i64 start = 0;
    i64 end = 0;
    i64 score = 0;
    std::string label;
};

using RegistryState = std::map<std::string, SceneRecord>;

struct FieldMap {
    std::map<std::string, std::string> values;
    bool syntax_ok = true;
    bool has(const std::string &key) const { return values.find(key) != values.end(); }
    std::size_t count() const { return values.size(); }
    std::string text(const std::string &key, const std::string &fallback) const {
        auto found = values.find(key);
        return found == values.end() ? fallback : found->second;
    }
};

struct OpResult {
    bool ok = false;
    std::string line;
};

struct ReportStats {
    i64 count = 0;
    i64 total_duration = 0;
    i64 mean_score = 0;
    i64 median_score = 0;
    i64 p90_score = 0;
    i64 outliers = 0;
};

std::vector<std::string> lex_tokenize(const std::string &line);
FieldMap lex_parse_fields(const std::vector<std::string> &tokens);
bool lex_parse_int(const std::string &text, i64 &value);
bool lex_parse_bounded(const std::string &text, i64 low, i64 high, i64 &value);
bool lex_valid_ident(const std::string &text, std::size_t limit);
bool lex_no_extra(const FieldMap &fields, std::initializer_list<const char *> allowed);
bool lex_exact_fields(const FieldMap &fields, std::initializer_list<const char *> allowed);
std::string lex_upper(const std::string &text);

std::string dom_status_error(Status status);
Scene dom_build_scene(const std::string &ident, i64 start, i64 end, i64 score, const std::string &label);
Status dom_validate_scene(const Scene &scene);
SceneRecord dom_scene_record(const Scene &scene);
Scene dom_scene_from_record(const std::string &ident, const SceneRecord &record);
std::string dom_score_band(i64 score);

class Registry {
  public:
    bool add(const Scene &scene);
    bool replace(const Scene &scene);
    bool remove(const std::string &ident);
    const Scene *get(const std::string &ident) const;
    std::size_t count() const;
    i64 total_duration() const;
    std::vector<Scene> list_all() const;
    RegistryState snapshot() const;
    void restore(const RegistryState &state);

  private:
    std::map<std::string, Scene> items_;
};

class JournalLog {
  public:
    void record(const std::string &action, const Registry &registry);
    std::size_t depth() const;
    int rewind(Registry &registry, i64 steps);
    std::string last_action() const;

  private:
    struct Frame {
        std::string action;
        RegistryState state;
    };
    std::deque<Frame> frames_;
};

class OperationEngine {
  public:
    OperationEngine(Registry &registry, JournalLog &journal);
    OpResult handle(const std::string &command, const std::vector<std::string> &tokens);
    bool is_mutation(const std::string &command) const;

  private:
    OpResult apply_register(const FieldMap &fields);
    OpResult apply_update(const FieldMap &fields);
    OpResult apply_remove(const FieldMap &fields);
    OpResult apply_rollback(const FieldMap &fields);

    Registry &registry_;
    JournalLog &journal_;
};

std::string met_render_scene(const std::string &prefix, const Scene &scene);
i64 met_median(std::vector<i64> scores);
i64 met_percentile_90(const std::vector<i64> &scores);
ReportStats met_summarize(const std::vector<Scene> &scenes);
std::string met_render_report(const ReportStats &stats);

bool srch_matches(const Scene &scene, i64 low, i64 high, bool has_label, const std::string &label);
std::vector<Scene> srch_filter(std::vector<Scene> scenes, i64 low, i64 high, bool has_label,
                               const std::string &label, const std::string &mode,
                               const std::string &order);
std::vector<Scene> srch_leaderboard(std::vector<Scene> scenes, std::size_t limit);
} // namespace engine
