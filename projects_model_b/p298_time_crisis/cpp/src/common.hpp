#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using ArgMap = std::unordered_map<std::string, std::string>;
using Names = std::initializer_list<const char *>;

constexpr i64 MAX_AGENTS = 128;
constexpr i64 MAX_JOURNAL = 1024;

enum class Status { Ok = 0, BadArg, NotFound, Empty };

struct CliError : public std::runtime_error {
    std::string code;
    explicit CliError(const std::string &value) : std::runtime_error(value), code(value) {}
};

struct Command {
    std::string verb;
    ArgMap args;
};

struct Agent {
    i64 id = 0;
    std::string call;
    std::string role;
    std::string zone;
    std::string status;
    i64 threat = 0;
    i64 ammo = 0;
    i64 medkits = 0;
    i64 score = 0;
    i64 kills = 0;
    i64 shots = 0;
    i64 engagements = 0;
};

bool parse_line(const std::string &line, Command &out);
void require_keys(const ArgMap &args, Names allowed, Names required);
i64 read_int(const ArgMap &args, const std::string &key, i64 low, i64 high);
std::optional<i64> read_opt_int(const ArgMap &args, const std::string &key, i64 low, i64 high);
std::string read_token(const ArgMap &args, const std::string &key, bool upper, bool lower);
std::optional<std::string> read_opt_token(const ArgMap &args, const std::string &key, bool lower);
std::string read_choice(const ArgMap &args, const std::string &key, Names choices);
std::optional<std::string> read_opt_choice(const ArgMap &args, const std::string &key, Names choices);

std::string status_for_threat(i64 threat);
Agent build_agent(i64 id, const std::string &call, const std::string &role,
                  const std::string &zone, i64 threat, i64 ammo, i64 medkits);
void apply_threat(Agent &agent, i64 drop);
std::string agent_line(const Agent &agent);
std::string rank_line(i64 rank, const Agent &agent);

class Registry {
public:
    bool contains(i64 id) const;
    Agent *get(i64 id);
    const Agent *get(i64 id) const;
    bool add(const Agent &agent);
    std::vector<Agent> values() const;
    std::vector<Agent> snapshot() const;
    void restore(const std::vector<Agent> &snapshot);
    std::size_t size() const;
    std::unordered_map<std::string, i64> status_counts() const;

private:
    std::unordered_map<i64, Agent> agents_;
    std::vector<i64> order_;
};

class Journal {
public:
    bool capture(const std::vector<Agent> &snapshot);
    std::pair<i64, std::size_t> rollback(Registry &registry, i64 steps);
    std::size_t depth() const;
    const std::vector<Agent> *last_snapshot() const;

private:
    std::vector<std::vector<Agent>> entries_;
    std::size_t limit_ = static_cast<std::size_t>(MAX_JOURNAL);
};

class OperationEngine {
public:
    OperationEngine(Registry &repository, Journal &journal);
    std::string init_agent(const ArgMap &args);
    std::string engage(const ArgMap &args);
    std::string resupply(const ArgMap &args);

private:
    void capture();
    Registry &repository_;
    Journal &journal_;
};

std::vector<Agent> sort_agents(const std::vector<Agent> &agents, const std::string &order);
std::vector<std::string> filter_agents(const Registry &repository, const ArgMap &args);

i64 percentile_nearest_rank(const std::vector<i64> &values, i64 percent);
i64 median_floor(const std::vector<i64> &values);
std::string mission_report(const Registry &repository);
std::vector<std::string> leaderboard(const Registry &repository, const ArgMap &args);
std::vector<std::string> report(const Registry &repository, const ArgMap &args);

int run();
} // namespace engine
