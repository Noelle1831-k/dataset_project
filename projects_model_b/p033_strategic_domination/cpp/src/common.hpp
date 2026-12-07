#pragma once
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <exception>
#include <iostream>
#include <map>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;
constexpr int kMaxTerritories = 96;
constexpr int kMaxHistory = 64;
constexpr i64 kMaxTroops = 9999;
constexpr i64 kMaxSupply = 9999;
constexpr i64 kMaxIntel = 999;

enum class StatusCode { Ok, BadArg, Syntax, Range, Duplicate, NotFound, Empty, State, Full, Cmd, Internal };
enum class Terrain { Plain, Forest, Hill, Fort };
enum class Status { Routed, Strained, Ready };

inline const char *codeName(StatusCode code) {
    switch (code) {
    case StatusCode::BadArg: return "ARG";
    case StatusCode::Syntax: return "SYNTAX";
    case StatusCode::Range: return "RANGE";
    case StatusCode::Duplicate: return "DUP";
    case StatusCode::NotFound: return "NOTFOUND";
    case StatusCode::Empty: return "EMPTY";
    case StatusCode::State: return "STATE";
    case StatusCode::Full: return "FULL";
    case StatusCode::Cmd: return "CMD";
    default: return "INTERNAL";
    }
}

class ProtocolError : public std::runtime_error {
public:
    explicit ProtocolError(StatusCode value) : std::runtime_error(codeName(value)), code(value) {}
    StatusCode code;
};

struct ParsedLine {
    std::string verb;
    std::map<std::string, std::string> pairs;
};

struct Territory {
    std::string tid;
    std::string faction;
    Terrain terrain = Terrain::Plain;
    i64 troops = 0;
    i64 supply = 0;
    i64 intel = 0;
};

struct Snapshot {
    i64 round = 1;
    std::vector<Territory> items;
};

bool validId(const std::string &value);
bool validFaction(const std::string &value);
i64 decodeInt(const std::string &raw);
ParsedLine parseLine(const std::string &raw);
std::string trim(const std::string &value);
bool terrainFromName(const std::string &name, Terrain &out);
std::string terrainName(Terrain terrain);
i64 scoreOf(const Territory &item);
Status statusOf(const Territory &item);
std::string statusName(Status status);

class Registry {
public:
    const std::vector<Territory> &all() const { return items_; }
    std::size_t count() const { return items_.size(); }
    Territory *get(const std::string &tid);
    const Territory *get(const std::string &tid) const;
    bool has(const std::string &tid) const;
    bool add(const Territory &item);
    bool remove(const std::string &tid);
    void clear();
    std::vector<Territory> snapshot() const;
private:
    std::vector<Territory> items_;
    std::unordered_map<std::string, std::size_t> index_;
};

class JournalLog {
public:
    void push(const std::vector<Territory> &items, i64 round);
    void clear() { snapshots_.clear(); }
    std::size_t size() const { return snapshots_.size(); }
    std::optional<Snapshot> rollback(int steps);
private:
    std::deque<Snapshot> snapshots_;
};

class Engine {
public:
    Engine();
    std::string init(const std::map<std::string, std::string> &pairs);
    std::string registerTerritory(const std::map<std::string, std::string> &pairs);
    std::string update(const std::map<std::string, std::string> &pairs);
    std::string advance(const std::map<std::string, std::string> &pairs);
    std::string remove(const std::map<std::string, std::string> &pairs);
    std::string rollback(const std::map<std::string, std::string> &pairs);
    Registry &registry() { return registry_; }
    const Registry &registry() const { return registry_; }
    std::size_t historySize() const { return journal_.size(); }
    const std::string &campaignName() const { return name_; }
    i64 round() const { return round_; }
private:
    void commit();
    Registry registry_;
    JournalLog journal_;
    i64 round_ = 1;
    std::string name_ = "frontier";
};

std::vector<const Territory *> filterRows(const std::vector<Territory> &items,
                                         const std::map<std::string, std::string> &pairs);
std::vector<const Territory *> rankRows(const std::vector<Territory> &items,
                                       const std::map<std::string, std::string> &pairs);
std::string renderRow(const Territory &item);
std::string renderTerritory(const Territory &item);
std::string renderRank(int position, const Territory &item);
std::string statsLine(const std::vector<Territory> &items);
} // namespace engine
