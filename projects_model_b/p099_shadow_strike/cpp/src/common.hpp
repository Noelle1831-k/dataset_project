#pragma once

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <deque>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
enum class MissionStatus { Active, Failed, Completed };

constexpr i64 MAX_AGENTS = 128;
constexpr i64 MAX_TARGETS = 128;

struct Fault : public std::runtime_error {
    std::string code;
    explicit Fault(const std::string &value)
        : std::runtime_error(value), code(value) {}
};

struct Mission {
    std::string mission_id;
    i64 security = 1;
    i64 alert_limit = 1;
    i64 turn_limit = 1;
    i64 alert = 0;
    i64 turn = 0;
    i64 silent_hits = 0;
    MissionStatus status = MissionStatus::Active;
};

struct Agent {
    std::string agent_id;
    i64 stealth = 0;
    i64 skill = 0;
    i64 strikes = 0;
    i64 detections = 0;
    i64 score = 0;
};

struct Target {
    std::string target_id;
    i64 guard = 0;
    i64 value = 1;
    bool active = true;
};

struct Parsed {
    std::string command;
    std::map<std::string, std::string> args;
};

struct JournalEntry {
    std::string kind;
    std::string first_id;
    std::string second_id;
    i64 score = 0;
    i64 strikes = 0;
    i64 detections = 0;
    bool target_active = true;
    i64 alert = 0;
    i64 turn = 0;
    MissionStatus status = MissionStatus::Active;
    i64 silent_hits = 0;
};

struct DeployResult {
    bool is_agent = true;
    Agent agent;
    Target target;
};

struct StrikeResult {
    std::string agent;
    std::string target;
    bool hit = false;
    bool silent = false;
    i64 points = 0;
    i64 alert = 0;
    i64 turn = 0;
    MissionStatus status = MissionStatus::Active;
};

struct RollbackResult {
    i64 reverted = 0;
    Mission mission;
};

struct Metrics {
    i64 agents = 0;
    i64 targets = 0;
    i64 active_targets = 0;
    i64 eliminated = 0;
    i64 silent_hits = 0;
    i64 completion_bp = 0;
    i64 average_score = 0;
    i64 median_score = 0;
    i64 max_score = 0;
    i64 efficiency_bp = 0;
};

bool has_key(const std::map<std::string, std::string> &args,
             const std::string &key);
Parsed tokenize(const std::string &line);
i64 parseInteger(const std::string &text);
void ensureKeys(const std::map<std::string, std::string> &args,
                const std::vector<std::string> &allowed);
i64 requireInt(const std::map<std::string, std::string> &args,
               const std::string &key, i64 low, i64 high);
i64 optionalInt(const std::map<std::string, std::string> &args,
                const std::string &key, i64 low, i64 high, i64 fallback);
std::string requireId(const std::map<std::string, std::string> &args,
                      const std::string &key);

Mission makeMission(const std::string &id, i64 security, i64 alertLimit,
                    i64 turnLimit);
Agent makeAgent(const std::string &id, i64 stealth, i64 skill);
Target makeTarget(const std::string &id, i64 guard, i64 value);
i64 attackRating(const Agent &agent);
i64 defenseRating(const Target &target, const Mission &mission);
bool isSuccess(const Agent &agent, const Target &target, const Mission &mission);
bool isSilent(const Agent &agent, const Target &target, const Mission &mission);
i64 exposureFor(const Agent &agent, const Target &target, const Mission &mission);
i64 pointsFor(const Target &target, bool silent);
MissionStatus resolveStatus(const Mission &mission, i64 activeTargets);
std::string statusName(MissionStatus status);

class Registry {
  public:
    void addAgent(const Agent &agent);
    void addTarget(const Target &target);
    Agent &getAgentMutable(const std::string &id);
    const Agent &getAgent(const std::string &id) const;
    Target &getTargetMutable(const std::string &id);
    const Target &getTarget(const std::string &id) const;
    bool removeAgent(const std::string &id);
    bool removeTarget(const std::string &id);
    i64 agentCount() const;
    i64 targetCount() const;
    i64 activeTargets() const;
    i64 eliminatedTargets() const;
    i64 totalScore() const;
    std::vector<Agent> agentList() const;
    std::vector<Target> targetList() const;

  private:
    std::unordered_map<std::string, Agent> agents_;
    std::unordered_map<std::string, Target> targets_;
};

class Journal {
  public:
    Journal() = default;
    void clear();
    std::size_t depth() const;
    void recordDeploy(const std::string &kind, const std::string &entityId);
    void recordStrike(const Agent &agent, const Target &target,
                      const Mission &mission);
    int rollback(int steps, Registry &registry, Mission &mission);

  private:
    std::deque<JournalEntry> entries_;
    std::size_t capacity_ = 2048;
};

class Engine {
  public:
    void initialize(const Parsed &parsed);
    bool initialized() const;
    const Mission &mission() const;
    Registry &registry();
    DeployResult deploy(const Parsed &parsed);
    StrikeResult strike(const Parsed &parsed);
    RollbackResult rollback(int steps);

  private:
    Mission &requireMission();
    std::optional<Mission> mission_;
    Registry registry_;
    Journal journal_;
};

std::vector<Agent> filterAgents(const Registry &registry,
                                const std::string &status,
                                const std::string &sortKey, i64 limit);
std::vector<Target> filterTargets(const Registry &registry,
                                  const std::string &status,
                                  const std::string &sortKey, i64 limit);
std::vector<Agent> leaderboard(const Registry &registry, i64 limit);

i64 medianOf(const std::vector<i64> &values);
Metrics evaluateMetrics(const Registry &registry, const Mission &mission);
std::string formatState(const Registry &registry, const Mission &mission);
std::string formatMetrics(const Registry &registry, const Mission &mission);
std::vector<std::string> formatLeaderboard(const std::vector<Agent> &rows);

} // namespace engine
