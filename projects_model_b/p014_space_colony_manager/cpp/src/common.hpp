#ifndef ENGINE_COMMON_HPP
#define ENGINE_COMMON_HPP

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };

struct PlanetSpec {
    i64 credits;
    i64 alloy;
    i64 food;
    i64 research;
    i64 pop;
    i64 morale;
};

struct BuildSpec {
    i64 credits;
    i64 alloy;
};

extern const std::map<std::string, PlanetSpec> PLANETS;
extern const std::map<std::string, BuildSpec> BUILD_SPECS;
constexpr i64 BASE_CAPACITY = 10;
constexpr i64 MAX_LEVEL = 5;

class GameError : public std::exception {
public:
    std::string code;
    std::string detail;
    GameError(const std::string& code_value, const std::string& detail_value = "");
    const char* what() const noexcept override;
};

class ParseError : public std::exception {
public:
    std::string message;
    explicit ParseError(const std::string& text);
    const char* what() const noexcept override;
};

struct Structure {
    int id = 0;
    std::string kind;
    int level = 1;
    std::string label() const;
};

struct ColonyState {
    std::string name;
    std::string planet;
    i64 credits = 0;
    i64 alloy = 0;
    i64 food = 0;
    i64 research = 0;
    i64 pop = 0;
    i64 morale = 0;
    int turn = 0;
    int built = 0;
    int upgraded = 0;
    int rollbacks = 0;
    int alerts = 0;
    int shortages = 0;
    int overcrowded = 0;
    ColonyState() = default;
    ColonyState(const std::string& colony_name, const std::string& world);
};

class Registry {
public:
    Registry();
    void reset();
    Structure& add(const std::string& kind, int level);
    Structure* get(const std::string& label);
    const Structure* get(const std::string& label) const;
    int count_kind(const std::string& kind) const;
    i64 capacity() const;
    const std::vector<Structure>& items() const;
    std::vector<Structure> snapshot() const;
    void restore(const std::vector<Structure>& rows);
private:
    std::vector<Structure> items_;
    int next_id_ = 1;
};

struct Event {
    i64 seq = 0;
    int turn = 0;
    std::string action;
    std::string detail;
};

struct Snapshot {
    ColonyState state;
    std::vector<Structure> structures;
};

class Journal {
public:
    Journal();
    void reset();
    void record(int turn, const std::string& action, const std::string& detail);
    void push(const Snapshot& snap);
    bool rewind(int steps, Snapshot& out);
    std::vector<Event> recent(int limit) const;
    std::size_t event_count() const;
private:
    std::vector<Event> events_;
    std::vector<Snapshot> history_;
    i64 sequence_ = 0;
};

struct ParseResult {
    bool blank = false;
    bool valid = true;
    std::string error;
    std::string command;
    std::map<std::string, std::string> args;
};

ParseResult parse_line(const std::string& line);
bool parse_int(const std::string& text, i64 low, i64 high, i64& out);
std::string lower_copy(const std::string& text);
std::string upper_copy(const std::string& text);
i64 structure_output(const std::string& kind, int level, const std::string& planet);

class OperationEngine {
public:
    OperationEngine();
    std::vector<std::string> init_colony(const std::map<std::string, std::string>& args);
    std::vector<std::string> build(const std::map<std::string, std::string>& args);
    std::vector<std::string> upgrade(const std::map<std::string, std::string>& args);
    std::vector<std::string> step(const std::map<std::string, std::string>& args);
    std::vector<std::string> rollback(const std::map<std::string, std::string>& args);
    bool initialized() const;
    const ColonyState& state() const;
    const Registry& registry() const;
    const Journal& journal() const;
private:
    void require_args(const std::map<std::string, std::string>& args,
                      std::initializer_list<std::string> allowed) const;
    void ready() const;
    Snapshot save();
    void load(const Snapshot& snap);
    void one_tick();
    bool ready_ = false;
    ColonyState state_;
    Registry registry_;
    Journal journal_;
};

std::vector<std::string> filter_structures(
    const std::vector<Structure>& items, const std::string& planet,
    const std::map<std::string, std::string>& args);
std::vector<std::string> render_report(const OperationEngine& engine);
}  // namespace engine

#endif
