#ifndef SECURITYSHIELD_COMMON_HPP
#define SECURITYSHIELD_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
constexpr i64 MAX_SCORE = 1000;
constexpr i64 QUARANTINE_RISK = 60;

enum class Status { Ok, BadArg, NotFound, Empty };

class CommandError : public std::exception {
public:
    explicit CommandError(std::string code) : code_(std::move(code)) {}
    const char* what() const noexcept override { return code_.c_str(); }
    const std::string& code() const { return code_; }
private:
    std::string code_;
};

struct Device {
    std::string id;
    std::string kind;
    i64 score = 0;
    std::string status = "active";
    i64 risk = 0;
    i64 scans = 0;
    Device snapshot() const { return *this; }
};

struct JournalEntry {
    std::string op;
    std::string id;
    std::optional<Device> previous;
};

struct StatusCounts {
    i64 active = 0;
    i64 quarantined = 0;
    i64 offline = 0;
};

class Registry {
public:
    std::size_t size() const;
    bool contains(const std::string& id) const;
    const Device* find(const std::string& id) const;
    Device* findMutable(const std::string& id);
    void put(const Device& device);
    bool erase(const std::string& id);
    void restore(const Device& device);
    std::vector<Device> all() const;
    StatusCounts statusCounts() const;
private:
    std::unordered_map<std::string, Device> items_;
};

class Journal {
public:
    std::size_t size() const;
    void record(const std::string& op, const std::string& id, const Device* previous);
    std::optional<JournalEntry> pop();
    void clear();
private:
    std::deque<JournalEntry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal) : registry_(registry), journal_(journal) {}
    std::vector<std::string> registerDevice(const std::vector<std::string>& tokens);
    std::vector<std::string> updateDevice(const std::vector<std::string>& tokens);
    std::vector<std::string> removeDevice(const std::vector<std::string>& tokens);
    std::vector<std::string> scanDevice(const std::vector<std::string>& tokens);
    std::vector<std::string> rollback(const std::vector<std::string>& tokens);
private:
    Registry& registry_;
    Journal& journal_;
};

struct FilterSpec {
    std::optional<std::string> kind;
    std::optional<std::string> status;
    i64 minScore = 0;
    i64 maxScore = MAX_SCORE;
    std::string sortKey = "id";
    std::string order = "asc";
    i64 limit = 10;
};

std::vector<std::string> tokenize(const std::string& line);
i64 decodeInteger(const std::string& token, i64 low, i64 high,
                  const std::string& code = "BAD_ARG");
std::map<std::string, std::string> decodeOptions(const std::vector<std::string>& tokens);
std::string validateId(const std::string& token);
std::string validateKind(const std::string& token);
std::string validateStatus(const std::string& token);
i64 validateScore(const std::string& token);
Device buildDevice(const std::string& id, const std::string& kind, i64 score);
FilterSpec parseFilter(const std::vector<std::string>& tokens);
std::vector<std::string> handleFilter(const Registry& registry,
                                      const std::vector<std::string>& tokens);
std::vector<std::string> handleReport(const Registry& registry,
                                      const std::vector<std::string>& tokens);
}  // namespace engine

#endif
