#pragma once

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cctype>
#include <deque>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {

using i64 = long long;

constexpr int MAX_TOKENS = 16;
constexpr int MAX_TOKEN_LEN = 64;
constexpr int MAX_STAT = 10000;
constexpr int MAX_TRAIN = 1000;
constexpr int MILESTONE = 9000;
constexpr int REGISTRY_CAP = 256;
constexpr int HISTORY_CAP = 512;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Pet {
    std::string id;
    int species = 0;
    i64 power = 0;
    i64 speed = 0;
    i64 bond = 0;

    Pet() = default;
    Pet(std::string pet_id, int kind, i64 p, i64 s, i64 b)
        : id(std::move(pet_id)), species(kind), power(p), speed(s), bond(b) {}
    i64 total() const;
    i64 skill(int code) const;
    Pet withSkill(int code, i64 value) const;
};

class Registry {
public:
    Registry() = default;
    int count() const;
    bool contains(const std::string& petId) const;
    const Pet* find(const std::string& petId) const;
    bool add(const Pet& pet);
    bool replace(const Pet& pet);
    bool remove(const std::string& petId);
    std::vector<Pet> allPets() const;
    i64 totalSum() const;
    std::unordered_map<std::string, Pet> snapshot() const;
    void restore(const std::unordered_map<std::string, Pet>& state);

private:
    std::unordered_map<std::string, Pet> pets_;
};

class Journal {
public:
    Journal() = default;
    int depth() const;
    void record(const Registry& registry);
    bool canRollback(int steps) const;
    bool rollback(Registry& registry, int steps);

private:
    std::deque<std::unordered_map<std::string, Pet>> snapshots_;
};

class OperationEngine {
public:
    OperationEngine(Registry& registry, Journal& journal)
        : registry_(registry), journal_(journal) {}
    std::string registerPet(const std::vector<std::string>& args);
    std::string train(const std::vector<std::string>& args);
    std::string remove(const std::vector<std::string>& args);
    std::string rollback(const std::vector<std::string>& args);

private:
    Registry& registry_;
    Journal& journal_;
};

class MetricsCalculator {
public:
    explicit MetricsCalculator(const Registry& registry) : registry_(registry) {}
    std::string report() const;

private:
    const Registry& registry_;
};

bool tokenizeLine(const std::string& line, std::vector<std::string>& tokens);
bool parseInteger(const std::string& raw, i64& value);
void uppercase(std::string& token);
std::string lowercase(const std::string& token);
bool validId(const std::string& raw);
int speciesCode(const std::string& raw);
int skillCode(const std::string& raw);
const char* skillName(int code);
i64 clampStat(i64 value);
i64 statValue(const Pet& pet, int stat);
bool predicate(i64 value, const std::string& op, i64 threshold);
std::vector<Pet> ranked(std::vector<Pet> pets);
std::string applyFilter(const Registry& registry, const std::vector<std::string>& args);
std::string leaderboard(const Registry& registry, const std::vector<std::string>& args);

}  // namespace engine
