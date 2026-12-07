#ifndef CITY_PLANNER_COMMON_HPP
#define CITY_PLANNER_COMMON_HPP

#include <array>
#include <cstdint>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

namespace engine {
using i64 = long long;

struct LexError {
    std::string code;
    explicit LexError(const std::string &value) : code(value) {}
};

struct ParsedRequest {
    bool present = false;
    bool stop = false;
    std::string command;
    std::map<std::string, std::string> fields;
};

enum class Kind { Res = 0, Com = 1, Ind = 2 };

struct Profile {
    i64 cost;
    i64 upgrade;
    i64 tax;
    i64 upkeep;
    i64 housing;
    i64 jobs;
};

struct Building {
    std::string ident;
    Kind kind = Kind::Res;
    std::string district;
    int level = 1;
};

struct CityState {
    bool active = false;
    i64 tick = 0;
    i64 treasury = 0;
    i64 population = 0;
    i64 happiness = 50;
    std::unordered_map<std::string, Building> buildings;
};

struct Totals {
    i64 capacity = 0;
    i64 jobs = 0;
    i64 tax = 0;
    i64 upkeep = 0;
};

struct KindCounts {
    std::array<int, 3> counts{{0, 0, 0}};
};

struct DistrictRow {
    std::string district;
    int buildings = 0;
    i64 capacity = 0;
    i64 jobs = 0;
    i64 tax = 0;
    i64 upkeep = 0;
    i64 score = 0;
};

ParsedRequest parseLine(const std::string &line);
bool hasField(const std::map<std::string, std::string> &fields,
              const std::string &key);
i64 parseInt(const std::map<std::string, std::string> &fields,
             const std::string &key, i64 fallback, i64 low, i64 high);
std::string parseIdent(const std::map<std::string, std::string> &fields,
                       const std::string &key, bool required = true);
std::string parseChoice(const std::map<std::string, std::string> &fields,
                        const std::string &key,
                        const std::vector<std::string> &valid,
                        const std::string &fallback,
                        const std::string &errorCode);

Kind parseKind(const std::string &text);
std::string kindName(Kind kind);
const Profile &profileFor(Kind kind);
CityState newState(i64 budget);
Building makeBuilding(const std::string &ident, const std::string &kind,
                      const std::string &district);
i64 buildingTax(const Building &building);
i64 buildingUpkeep(const Building &building);
i64 buildingCapacity(const Building &building);
i64 buildingJobs(const Building &building);
i64 clampValue(i64 value, i64 low, i64 high);
i64 targetPopulation(i64 capacity, i64 jobs);
i64 movePopulation(i64 current, i64 target);
i64 happinessTarget(i64 population, i64 capacity, i64 jobs);
i64 moveHappiness(i64 current, i64 target);

class Registry {
public:
    Registry() = default;
    void reset(i64 budget);
    bool active() const;
    CityState snapshot() const;
    void restore(const CityState &snap);
    Building *get(const std::string &ident);
    const Building *get(const std::string &ident) const;
    bool add(const Building &building);
    bool remove(const std::string &ident);
    int count() const;
    std::vector<Building> ordered() const;
    Totals totals() const;
    KindCounts kindCounts() const;
    CityState &raw();
    const CityState &raw() const;

private:
    CityState state_;
};

class JournalLog {
public:
    void clear();
    void record(const CityState &snapshot, const std::string &label);
    int count() const;
    bool canRollback(int amount) const;
    CityState popLast();
    std::vector<std::string> labels() const;

private:
    struct Entry {
        std::string label;
        CityState state;
    };
    std::vector<Entry> entries_;
};

class OperationEngine {
public:
    OperationEngine(Registry &registry, JournalLog &journal);
    std::string initialize(const std::map<std::string, std::string> &fields);
    std::string build(const std::map<std::string, std::string> &fields);
    std::string upgrade(const std::map<std::string, std::string> &fields);
    std::string demolish(const std::map<std::string, std::string> &fields);
    std::string step(const std::map<std::string, std::string> &fields);
    std::string rollback(const std::map<std::string, std::string> &fields);

private:
    void requireActive() const;
    Registry &registry_;
    JournalLog &journal_;
};

i64 meanLevelX100(const std::vector<Building> &buildings);
i64 medianLevelX100(const std::vector<Building> &buildings);
i64 levelSpread(const std::vector<Building> &buildings);
i64 utilizationX100(i64 population, i64 capacity);
i64 districtScore(const DistrictRow &row);
std::vector<std::string> renderSummary(const Registry &registry);
std::string renderRow(const Building &building);
std::string renderRank(int position, const DistrictRow &row);

std::vector<DistrictRow> collectDistricts(const Registry &registry);
std::vector<std::string> runQuery(const Registry &registry,
                                  const std::map<std::string, std::string> &fields);

std::vector<std::string> dispatchCommand(OperationEngine &engine,
                                         const Registry &registry,
                                         const std::string &command,
                                         const std::map<std::string, std::string> &fields);
int runStream(std::istream &source);
}  // namespace engine

#endif
