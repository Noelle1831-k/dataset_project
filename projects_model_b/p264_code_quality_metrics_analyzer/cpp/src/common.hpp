#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <initializer_list>
#include <iostream>
#include <limits>
#include <map>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, BadValue, NotFound, Exists, Empty };

struct ParsedLine {
    std::string command;
    std::map<std::string, std::string> args;
    bool error = false;
};

ParsedLine lexLine(const std::string& raw);
bool parseInteger(const std::string& text, i64& value);
bool validId(const std::string& value);
bool exactKeys(const ParsedLine& line, std::initializer_list<std::string> keys);

struct Project {
    std::string projectId;
    i64 complexity = 0;
    i64 duplication = 0;
    i64 coverage = 0;
    i64 style = 0;
};

const std::vector<std::string>& fieldNames();
bool fieldLimits(const std::string& fieldName, i64& minimum, i64& maximum);
bool inBounds(const std::string& fieldName, i64 value);
i64 fieldValue(const Project& project, const std::string& fieldName);
Project withField(const Project& project, const std::string& fieldName, i64 value);

class Registry {
public:
    const Project* get(const std::string& projectId) const;
    bool add(const Project& project);
    bool replace(const Project& project);
    bool remove(const std::string& projectId);
    std::vector<Project> all() const;
    void replaceAll(const std::vector<Project>& projects);
    std::size_t count() const;

private:
    std::unordered_map<std::string, Project> items_;
};

class Journal {
public:
    void record(const std::vector<Project>& projects);
    int undo(int steps, std::vector<Project>& restore);
    int depth() const;
    bool hasSnapshots() const;

private:
    std::vector<std::vector<Project>> snapshots_;
};

struct Outcome {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

std::string statusCode(Status status);

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal);
    Outcome registerProject(const Project& project);
    Outcome update(const std::string& projectId, const std::string& fieldName, i64 value);
    Outcome remove(const std::string& projectId);
    Outcome rollback(int steps);
    const Registry& registry() const;

private:
    Registry& registry_;
    Journal& journal_;
};

i64 computeScore(const Project& project);
std::string gradeFor(i64 score);
std::vector<std::string> alertsFor(const Project& project);
std::string mutationLine(const std::string& action, const Project& project,
                         const std::string& fieldName = "", i64 value = 0);
std::string reportLine(const Project& project);
std::string projectLine(const Project& project);
std::string rankLine(int rank, const Project& project);
std::string rollbackLine(int applied, int remaining);

std::vector<Project> filterProjects(const std::vector<Project>& projects,
                                    const std::string& fieldName, i64 minimum, i64 maximum);
std::vector<Project> leaderboard(const std::vector<Project>& projects, int limit);
} // namespace engine
