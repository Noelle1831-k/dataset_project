#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <map>
#include <string>
#include <utility>
#include <vector>

namespace engine {

using i64 = long long;
using Args = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty };

struct Result {
    Status status = Status::Ok;
    std::string code;
    std::vector<std::string> lines;
    bool ok() const { return status == Status::Ok; }
};

Result success(std::vector<std::string> lines);
Result failure(const std::string& code);
Result failure(const std::string& code, Status status);

struct Territory {
    std::string tid;
    std::string name;
    std::string terrain;
    std::string owner;
    i64 troops = 0;
    i64 fort = 0;
    i64 resource = 0;
    i64 power() const;
    bool valid() const;
};

const std::map<std::string, i64>& terrains();
const std::vector<std::string>& owners();
i64 terrainDef(const std::string& terrain);
i64 capacity(const Territory& territory);
std::vector<Territory> buildWorld();
std::string capitalId();

class Registry {
public:
    void add(const Territory& territory);
    Territory* get(const std::string& tid);
    const Territory* get(const std::string& tid) const;
    std::vector<std::string> ids() const;
    std::vector<Territory> all() const;
    std::vector<Territory> owned() const;
    i64 ownedCount() const;
    i64 totalTroops() const;
    i64 income() const;
    std::size_t count() const;
private:
    std::map<std::string, Territory> byId_;
};

struct GameState {
    Registry registry;
    std::string faction;
    i64 gold = 0;
    i64 turn = 0;
    bool initialized = false;
};

class Journal {
public:
    explicit Journal(std::size_t limit = 64);
    void push(const std::string& label, const GameState& state);
    bool rollback(i64 steps, GameState* out);
    std::size_t size() const;
private:
    std::vector<std::pair<std::string, GameState>> entries_;
    std::size_t limit_;
};

class Engine {
public:
    GameState state;
    Journal journal;
    Result init(const Args& args);
    Result recruit(const Args& args);
    Result fortify(const Args& args);
    Result march(const Args& args);
    Result tick(const Args& args);
    Result rollback(const Args& args);
    Result inspect(const Args& args);
    void record(const std::string& label);
};

std::string upperOf(const std::string& raw);
std::string trimOf(const std::string& raw);
bool hasKey(const Args& args, const std::string& key);
Status parseLine(const std::string& raw, std::string* verb, Args* args,
                 std::string* code);
bool intArg(const Args& args, const std::string& key, i64 low, i64 high,
            i64* out, std::string* code);
bool tokenArg(const Args& args, const std::string& key,
              const std::vector<std::string>& allowed, std::string* out,
              std::string* code);
std::string idArg(const Args& args, const std::string& key, std::string* code);

i64 meanOf(const std::vector<i64>& values);
i64 medianOf(const std::vector<i64>& values);
i64 dominanceBp(i64 owned, i64 total);
std::string renderTerritory(const Territory& territory);
std::string renderReport(const GameState& state);
std::string renderFilter(const std::vector<Territory>& items);
std::string renderBoard(i64 k, const std::vector<Territory>& items);

std::vector<Territory> filterTerritories(const Registry& registry,
                                         const std::string& terrain,
                                         bool hasTerrain,
                                         const std::string& owner,
                                         bool hasOwner);
std::vector<Territory> rankByPower(const Registry& registry);
std::vector<Territory> takeRange(const std::vector<Territory>& items,
                                 i64 start, i64 stop);
Result handleFilter(const Args& args, const Registry& registry);
Result handleLeaderboard(const Args& args, const Registry& registry);

}  // namespace engine

#endif
