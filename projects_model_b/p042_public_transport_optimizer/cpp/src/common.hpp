#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
namespace engine {
using i64 = long long;
enum class Status { Ok, BadArg, NotFound, Empty };
struct Error {
    std::string code;
    explicit Error(const std::string &value) : code(value) {}
};
struct Route {
    std::string id;
    std::string mode;
    int distance = 0;
    int minutes = 0;
    int fare = 0;
    int transfers = 0;
    int comfort = 0;
};
extern const std::vector<std::string> MODES;
extern const std::vector<std::string> REGISTER_KEYS;
extern const std::vector<std::string> UPDATE_KEYS;
using Fields = std::map<std::string, std::string>;
using Tokens = std::vector<std::string>;
Tokens lexTokenize(const std::string &line);
int lexInt(const std::string &text, int low, int high);
std::string lexId(const std::string &text);
std::string lexMode(const std::string &text);
Fields lexFields(const Tokens &tokens, const std::vector<std::string> &allowed,
                const std::vector<std::string> &required);
Route domCreate(const Fields &fields);
Route domUpdate(const Route &route, const Fields &fields);
i64 domScore(const Route &route);
class Registry {
public:
    void add(const Route &route);
    Route get(const std::string &id) const;
    void replace(const Route &route);
    void remove(const std::string &id);
    int count() const;
    std::vector<Route> all() const;
    std::unordered_map<std::string, Route> snapshot() const;
    void restore(const std::unordered_map<std::string, Route> &snapshot);
    std::map<std::string, int> modeCounts() const;
private:
    std::unordered_map<std::string, Route> routes_;
    int added_ = 0;
    int removed_ = 0;
};
class Journal {
public:
    explicit Journal(Registry &registry);
    int commit(const std::string &action);
    int rollback(int steps);
    int depth() const;
    std::vector<std::string> history() const;
private:
    Registry &registry_;
    std::vector<std::unordered_map<std::string, Route>> states_;
    std::vector<std::string> entries_;
};
class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::string registerRoute(const Tokens &tokens);
    std::string updateRoute(const Tokens &tokens);
    std::string removeRoute(const Tokens &tokens);
    std::string rollback(const Tokens &tokens);
private:
    Registry &registry_;
    Journal &journal_;
};
std::string searchFilter(Registry &registry, const Tokens &tokens);
std::string searchRank(Registry &registry, const Tokens &tokens);
int searchCompare(const Route &left, const Route &right, const std::string &ordering);
std::string metricsReport(Registry &registry, Journal &journal);
}
