#ifndef QUEST_COMMON_HPP
#define QUEST_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <exception>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

constexpr int MAX_OBJECTIVES = 4;
constexpr i64 MAX_REWARD = 100000;
constexpr i64 MAX_TARGET = 1000;
constexpr i64 MAX_AMOUNT = 1000;
constexpr i64 MAX_ROLLBACK = 100;
constexpr i64 MAX_LIMIT = 50;
constexpr int MAX_QUESTS = 64;
constexpr int MAX_SNAPSHOTS = 1024;

enum class Status { Ok = 0, Syntax, BadArg, NotFound, Duplicate, State, Full, Empty, Command };
enum class QuestState { Active = 0, Ready = 1, Completed = 2 };

class EngineError : public std::exception {
public:
    explicit EngineError(Status code) : code_(code) {}
    Status code() const { return code_; }
    const char* what() const noexcept override { return "engine error"; }
private:
    Status code_;
};

struct FilterSpec {
    bool has_status = false;
    std::string status;
    i64 min_reward = 0;
    i64 max_reward = MAX_REWARD;
    std::string sort_key = "id";
    std::string direction = "asc";
    i64 limit = MAX_LIMIT;
};

struct Quest {
    std::string id;
    i64 reward = 0;
    std::vector<i64> targets;
    std::vector<i64> progress;
    QuestState status = QuestState::Active;

    i64 total_target() const;
    i64 total_progress() const;
    i64 percent_bps() const;
    bool all_objectives_done() const;
    void refresh_status();
    std::string snapshot_row() const;
};

class Registry {
public:
    int size() const;
    bool empty() const;
    void add(Quest quest);
    Quest* find(const std::string& id);
    const Quest* find(const std::string& id) const;
    Quest& require(const std::string& id);
    const Quest& require(const std::string& id) const;
    const std::vector<Quest>& all() const;
    i64 status_count(QuestState state) const;
    i64 reward_total() const;
private:
    std::vector<Quest> items_;
    std::unordered_map<std::string, int> index_;
};

struct Snapshot {
    Registry registry;
    i64 xp = 0;
    i64 revision = 0;
};

class Journal {
public:
    void reset(const Snapshot& snapshot);
    bool can_checkpoint() const;
    void checkpoint(const Snapshot& snapshot);
    Snapshot restore(i64 target_revision) const;
    void truncate(i64 target_revision);
    i64 size() const;
private:
    std::vector<Snapshot> snapshots_;
};

class OperationEngine {
public:
    OperationEngine();
    std::vector<std::string> register_quest(const std::string& id, i64 reward,
                                            const std::vector<i64>& targets);
    std::vector<std::string> advance(const std::string& id, int objective_no, i64 amount);
    std::vector<std::string> complete(const std::string& id);
    std::vector<std::string> rollback(i64 steps);
    const Registry& registry() const { return registry_; }
    i64 xp() const { return xp_; }
    i64 revision() const { return revision_; }
private:
    Snapshot payload() const;
    void commit();
    Registry registry_;
    Journal journal_;
    i64 xp_ = 0;
    i64 revision_ = 0;
};

std::string status_name(QuestState state);
QuestState status_value(const std::string& name);
Quest build_quest(const std::string& id, i64 reward, const std::vector<i64>& targets);
i64 validate_progress(const Quest& quest, int objective_index, i64 amount);

std::vector<std::string> tokenize(const std::string& line);
i64 parse_integer(const std::string& token, i64 low, i64 high);
std::string parse_quest_id(const std::string& token);
std::vector<i64> parse_targets(const std::string& token);
FilterSpec parse_filters(const std::vector<std::string>& tokens);

std::vector<Quest> sort_quests(std::vector<Quest> quests, const std::string& sort_key,
                               const std::string& direction);
std::vector<std::string> filter_quests(const std::vector<Quest>& quests, const FilterSpec& spec);
std::vector<std::string> build_leaderboard(const std::vector<Quest>& quests, i64 count);

struct Metrics {
    i64 count = 0;
    i64 active = 0;
    i64 ready = 0;
    i64 completed = 0;
    i64 xp = 0;
    i64 total_reward = 0;
    i64 mean_reward = 0;
    i64 median_reward = 0;
    i64 completion_bps = 0;
    i64 avg_progress_bps = 0;
    i64 outliers = 0;
};

Metrics evaluate_metrics(const std::vector<Quest>& quests, i64 xp);
std::vector<std::string> render_report(const std::vector<Quest>& quests, i64 xp);

std::vector<std::string> dispatch(OperationEngine& engine, const std::string& command,
                                  const std::vector<std::string>& args);
std::string status_text(Status code);
}

#endif
