#pragma once

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok = 0,
    BadArg,
    NotFound,
    Empty,
    Conflict,
    NoHistory,
    Syntax,
    Unknown
};

constexpr i64 kAttrMin = 0;
constexpr i64 kAttrMax = 100;
constexpr i64 kComplexityMin = 1;
constexpr i64 kComplexityMax = 10;
constexpr i64 kProgressionMin = 0;
constexpr i64 kProgressionMax = 100;
constexpr i64 kReadyLimit = 350;
constexpr i64 kTrainingLimit = 650;
constexpr i64 kOutlierMargin = 200;
constexpr std::size_t kJournalLimit = 100;

struct Skill {
    std::string skill;
    i64 attr = 0;
    i64 complexity = 1;
    i64 progression = 0;
};

struct DecodedSkill {
    std::string skill;
    bool has_attr = false;
    bool has_complexity = false;
    bool has_progression = false;
    i64 attr = 0;
    i64 complexity = 1;
    i64 progression = 0;
};

struct Lexed {
    std::string command;
    std::map<std::string, std::string> values;
    Status status = Status::Ok;
};

struct Bands {
    i64 ready = 0;
    i64 training = 0;
    i64 blocked = 0;
};

struct SkillRegistry {
    std::unordered_map<std::string, Skill> items;

    std::size_t count() const;
    bool exists(const std::string& skill_id) const;
    const Skill* find(const std::string& skill_id) const;
    void add(const Skill& value);
    void put(const Skill& value);
    bool remove(const std::string& skill_id);
    std::vector<Skill> all() const;
    Bands bands() const;
    std::unordered_map<std::string, Skill> snapshot() const;
    void restore(const std::unordered_map<std::string, Skill>& state);
};

struct JournalEntry {
    std::string label;
    std::unordered_map<std::string, Skill> state;
};

struct JournalLog {
    std::deque<JournalEntry> entries;
    std::size_t limit = kJournalLimit;

    void record(const SkillRegistry& registry, const std::string& label);
    std::size_t depth() const;
    bool rollback(SkillRegistry& registry, i64 steps);
};

struct OperationEngine {
    SkillRegistry& registry;
    JournalLog& journal;

    OperationEngine(SkillRegistry& store, JournalLog& history)
        : registry(store), journal(history) {}
    std::vector<std::string> register_skill(
        const std::map<std::string, std::string>& values);
    std::vector<std::string> update_skill(
        const std::map<std::string, std::string>& values);
    std::vector<std::string> remove_skill(
        const std::map<std::string, std::string>& values);
    std::vector<std::string> rollback_skills(
        const std::map<std::string, std::string>& values);
};

struct Stats {
    i64 mean = 0;
    i64 median = 0;
    i64 p90 = 0;
    i64 maximum = 0;
    i64 minimum = 0;
    i64 outliers = 0;
};

bool parse_line(const std::string& line, Lexed& out);
bool parse_int_strict(const std::string& text, i64 low, i64 high, i64& out);
bool parse_slug(const std::string& text, std::string& out);
bool has_only_keys(const std::map<std::string, std::string>& values,
                   std::initializer_list<std::string> allowed);
bool decode_skill(const std::map<std::string, std::string>& values,
                  bool require_all, DecodedSkill& out);

i64 compute_score(i64 attr, i64 complexity, i64 progression);
i64 score_of(const Skill& value);
std::string band_for(i64 score);
bool build_skill(const std::string& skill_id, i64 attr, i64 complexity,
                 i64 progression, Skill& out);
Skill apply_changes(const Skill& current, const DecodedSkill& fields);
std::string render_skill_row(const Skill& value);

std::vector<std::string> evaluate_query(const SkillRegistry& registry,
                                        const std::map<std::string, std::string>& values);
std::vector<std::string> evaluate_leaderboard(
    const SkillRegistry& registry,
    const std::map<std::string, std::string>& values);

Stats calculate_stats(const std::vector<i64>& values);
std::vector<std::string> evaluate_report(const SkillRegistry& registry);

}  // namespace engine
