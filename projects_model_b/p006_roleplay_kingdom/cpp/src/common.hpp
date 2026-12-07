#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <deque>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status {
    Ok = 0, BadArg, NotFound, Empty, Syntax, Duplicate,
    Insufficient, Limit, RollbackRange
};

struct Command {
    std::string verb;
    std::map<std::string, std::string> params;
};

struct Kingdom {
    std::string kid;
    std::string name;
    i64 gold = 0;
    i64 food = 0;
    i64 troops = 0;
    i64 pop = 1;
    i64 stability = 50;
    i64 farm = 0;
    i64 barracks = 0;
    i64 market = 0;
    i64 wall = 0;
};

struct Snapshot {
    std::vector<Kingdom> items;
    std::map<std::pair<std::string, std::string>, std::string> relations;
    i64 turns = 0;
};

struct Registry {
    std::vector<Kingdom> items;
    std::unordered_map<std::string, int> byId;
    std::map<std::pair<std::string, std::string>, std::string> relations;
    int capacity = 128;
};

struct Journal {
    std::deque<Snapshot> snapshots;
    int limit = 48;
};

struct Result {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

inline constexpr i64 MAX_RESOURCE = 2000000;
inline constexpr i64 MAX_POP = 1000000;
inline const std::vector<std::string> BUILD_TYPES = {"farm", "barracks", "market", "wall"};
inline const std::vector<std::string> STANCES = {"neutral", "ally", "war"};
inline const std::map<std::string, std::pair<i64, i64>> BUILD_COST = {
    {"farm", {50, 20}}, {"barracks", {70, 30}},
    {"market", {60, 10}}, {"wall", {90, 40}}
};

Result okResult(std::vector<std::string> lines);
Result errResult(Status status);
std::string statusError(Status status);

Status lexTokenize(const std::string& line, Command& command);
Status lexParseUint(const std::string& text, i64& value);
bool lexValidAtom(const std::string& text, std::size_t limit = 32);
Status lexCheckKeys(const Command& command, const std::vector<std::string>& required,
                    const std::vector<std::string>& optional = {});

i64 domClamp(i64 value, i64 low, i64 high);
i64 domPower(const Kingdom& kingdom);
Kingdom domMakeKingdom(const std::string& kid, const std::string& name,
                       i64 gold, i64 food, i64 troops, i64 pop);

Status regAdd(Registry& registry, const Kingdom& kingdom);
Kingdom* regGet(Registry& registry, const std::string& kid);
const Kingdom* regGet(const Registry& registry, const std::string& kid);
const std::vector<Kingdom>& regAll(const Registry& registry);
void regRelationSet(Registry& registry, const std::string& left,
                    const std::string& right, const std::string& stance);
std::string regRelationGet(const Registry& registry, const std::string& left,
                           const std::string& right);
std::pair<int, int> regRelationCounts(const Registry& registry, const std::string& kid);
std::pair<int, int> regPairCounts(const Registry& registry);
Snapshot regSnapshot(const Registry& registry);
void regRestore(Registry& registry, const Snapshot& snapshot);

void jrnCapture(Journal& journal, const Registry& registry, i64 turns);
Status jrnRollback(Journal& journal, Registry& registry, i64 steps, i64& turns);

Result opsRegister(Registry& registry, Journal& journal, i64& turns, const Command& command);
Result opsBuild(Registry& registry, Journal& journal, i64& turns, const Command& command);
Result opsAct(Registry& registry, Journal& journal, i64& turns, const Command& command);
Result opsStep(Registry& registry, Journal& journal, i64& turns, const Command& command);
Result opsDiplomacy(Registry& registry, Journal& journal, i64& turns, const Command& command);
Result opsRollback(Registry& registry, Journal& journal, i64& turns, const Command& command);

std::string srchFormatRow(const Kingdom& kingdom);
Result srchFilter(const Registry& registry, const Command& command);
Result srchLeaderboard(const Registry& registry, const Command& command);
Result srchReport(const Registry& registry, const Command& command);

std::string metRollup(const Registry& registry);
std::string metState(const Registry& registry, i64 turns);
} // namespace engine
