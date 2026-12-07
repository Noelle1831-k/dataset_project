#pragma once

#include <algorithm>
#include <charconv>
#include <cctype>
#include <cstdint>
#include <iostream>
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct CommandError {
    explicit CommandError(std::string value) : code(std::move(value)) {}
    std::string code;
};

[[noreturn]] void fail(const std::string &code);

struct Project {
    std::string ident;
    i64 budget = 0;
    i64 deadline = 0;
    i64 progress = 0;
    i64 spent = 0;
};

struct FilterSpec {
    std::optional<std::string> status;
    i64 minProgress = 0;
    i64 maxSpend = 1000000000000000LL;
    std::string sort = "id";
    bool desc = false;
    int top = 200;
};

struct Summary {
    i64 count = 0;
    i64 budget = 0;
    i64 spent = 0;
    i64 utilization = 0;
    i64 avgProgress = 0;
    i64 medianProgress = 0;
    i64 p90Progress = 0;
    i64 riskMean = 0;
    i64 outliers = 0;
    i64 done = 0;
    i64 critical = 0;
};

std::vector<std::string> tokenizeLine(const std::string &line);
i64 decodeInt(const std::string &token, i64 low, i64 high);
std::string decodeId(const std::string &token);
std::map<std::string, std::string> decodePairs(
    const std::vector<std::string> &tokens,
    const std::vector<std::string> &allowed);
std::string decodeEnum(const std::string &token,
                       const std::vector<std::string> &choices);

inline constexpr i64 BUDGET_MAX = 1000000000000LL;
inline constexpr i64 DEADLINE_MAX = 100000;
inline constexpr i64 PROGRESS_MAX = 10000;
inline constexpr i64 RISK_CRITICAL = 7000;
inline constexpr i64 RISK_WATCH = 3500;

i64 clampValue(i64 value, i64 low, i64 high);
i64 deadlinePressure(const Project &project);
i64 overspendBp(const Project &project);
i64 riskScore(const Project &project);
std::string deriveStatus(const Project &project);
Project buildProject(const std::string &ident, i64 budget, i64 deadline);
Project applyUpdate(const Project &project, i64 progressDelta, i64 spendDelta);

class Registry {
public:
    void add(const Project &project);
    bool contains(const std::string &ident) const;
    Project get(const std::string &ident) const;
    void replace(const Project &project);
    void restore(const Project &project);
    Project remove(const std::string &ident);
    std::vector<Project> allProjects() const;
    std::size_t count() const;
private:
    std::map<std::string, Project> projects_;
};

class Journal {
public:
    struct Entry {
        std::string kind;
        std::string ident;
        Project project;
        bool hasProject = false;
    };
    void recordRegister(const std::string &ident);
    void recordSnapshot(const std::string &kind, const Project &project);
    Entry pop();
    std::size_t remaining() const;
    bool empty() const;
private:
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::vector<std::string> registerProject(const std::vector<std::string> &tokens);
    std::vector<std::string> updateProject(const std::vector<std::string> &tokens);
    std::vector<std::string> removeProject(const std::vector<std::string> &tokens);
    std::vector<std::string> rollback(const std::vector<std::string> &tokens);
private:
    Registry &registry_;
    Journal &journal_;
};

FilterSpec parseFilter(const std::vector<std::string> &tokens);
i64 metricValue(const Project &project, const std::string &metric);
std::vector<Project> filterProjects(const std::vector<Project> &projects,
                                    const FilterSpec &spec);
std::vector<Project> leaderboard(const std::vector<Project> &projects,
                                 const std::string &metric, int top);

Summary calculate(const std::vector<Project> &projects);
std::string renderReport(const std::vector<Project> &projects);
std::string renderProject(const Project &project);

}  // namespace engine
