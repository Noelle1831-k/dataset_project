#ifndef STARGAZER_COMMON_HPP
#define STARGAZER_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok, BadArg, BadId, BadField, NotFound, Exists, Syntax,
    RollbackRange, Capacity, Unknown
};

std::string statusCode(Status status);
class ProtocolError : public std::runtime_error {
public:
    explicit ProtocolError(Status status)
        : std::runtime_error(statusCode(status)), status_(status) {}
    Status status() const { return status_; }
private:
    Status status_;
};
[[noreturn]] void reject(Status status);

std::vector<std::string> lexLine(const std::string &line);
i64 parseInt(const std::string &text, i64 low, i64 high);
std::string parseIdentifier(const std::string &text);
std::string parseName(const std::string &text, bool allowDash, std::size_t maxLen);
std::pair<std::string, std::string> splitPair(const std::string &token);

struct Celestial {
    std::string id;
    std::string kind;
    i64 magnitude = 0;
    i64 ra = 0;
    i64 dec = 0;
    std::string constellation;
};
Celestial buildObject(const std::vector<std::string> &fields);
Celestial applyFields(const Celestial &object,
                      const std::vector<std::pair<std::string, std::string>> &changes);

class Registry {
public:
    bool contains(const std::string &id) const;
    const Celestial &get(const std::string &id) const;
    void add(const Celestial &object);
    void replace(const Celestial &object);
    void remove(const std::string &id);
    std::vector<const Celestial *> ordered() const;
    std::unordered_map<std::string, Celestial> snapshot() const;
    void restore(const std::unordered_map<std::string, Celestial> &state);
    std::size_t count() const;
    std::map<std::string, i64> kindCounts() const;
private:
    std::unordered_map<std::string, Celestial> items_;
};

using Snapshot = std::unordered_map<std::string, Celestial>;
class Journal {
public:
    void push(const Snapshot &snapshot);
    Status rollback(int steps, Snapshot &snapshot);
    std::size_t depth() const;
private:
    std::deque<Snapshot> states_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, Journal &journal);
    std::string registerObject(const std::vector<std::string> &args);
    std::string updateObject(const std::vector<std::string> &args);
    std::string removeObject(const std::vector<std::string> &args);
    int rollback(int steps);
private:
    Registry &registry_;
    Journal &journal_;
};

struct FilterSpec {
    bool hasKind = false;
    bool hasConstellation = false;
    bool hasMagMin = false;
    bool hasMagMax = false;
    bool hasRaMin = false;
    bool hasRaMax = false;
    bool hasDecMin = false;
    bool hasDecMax = false;
    std::string kind;
    std::string constellation;
    i64 magMin = 0, magMax = 0, raMin = 0, raMax = 0, decMin = 0, decMax = 0;
};

FilterSpec parseFilter(const std::vector<std::string> &tokens);
bool matches(const Celestial &object, const FilterSpec &spec);
std::vector<const Celestial *> filterObjects(const Registry &registry, const FilterSpec &spec);
std::vector<const Celestial *> leaderboard(const Registry &registry, int limit);

class MetricsCalculator {
public:
    std::string formatObject(const Celestial &object) const;
    std::string report(const Registry &registry) const;
};
}
#endif
