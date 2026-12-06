#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

constexpr int kMaxSkills = 200;
constexpr int kMaxRank = 5;
constexpr int kMaxHistory = 100;

struct Skill {
    int id;
    std::string name;
    int cost;
    int power;
    int tier;
    int req_level;
    int rank;
    Skill(int id_value, const std::string &skill_name, int cost_value,
          int power_value, int tier_value, int req_value);
    int score() const;
};

struct PlannerState {
    int level;
    int xp;
    int skill_points;
    std::vector<Skill> skills;
    PlannerState();
    void reset(int level_value, int xp_value, int points);
    Skill *find(int skill_id);
    const Skill *find(int skill_id) const;
    std::vector<const Skill *> learned() const;
    bool add(const Skill &skill);
    PlannerState clone() const;
    void restore(const PlannerState &snapshot);
};

struct HistoryEntry {
    std::string label;
    PlannerState snapshot;
    HistoryEntry(const std::string &action, const PlannerState &state);
};

class History {
  public:
    void clear();
    void record(const PlannerState &state, const std::string &label);
    std::string undo(PlannerState &state);
    std::size_t size() const;
  private:
    std::vector<HistoryEntry> entries_;
};

std::vector<std::string> split_words(const std::string &line);
bool parse_int(const std::string &token, int low, int high, int *out);
bool parse_name(const std::string &token, std::string *out);

std::string cmd_init(PlannerState &state, History &history,
                     const std::vector<std::string> &args);
std::string cmd_add(PlannerState &state, History &history,
                    const std::vector<std::string> &args);
std::string cmd_plan(PlannerState &state, History &history,
                     const std::vector<std::string> &args);
std::string cmd_list(const PlannerState &state,
                     const std::vector<std::string> &args);
std::vector<const Skill *> top_skills(const PlannerState &state, int limit);
std::string cmd_top(const PlannerState &state,
                    const std::vector<std::string> &args);

struct BuildStats {
    int learned;
    int ranks;
    int invested;
    int power;
    int tier_bonus;
    int synergy;
    int total;
    int efficiency;
    int best;
};

BuildStats compute_stats(const PlannerState &state);
std::string cmd_stats(const PlannerState &state,
                      const std::vector<std::string> &args);
