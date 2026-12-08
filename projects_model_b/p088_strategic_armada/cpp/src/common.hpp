#pragma once
#include <algorithm>
#include <charconv>
#include <cctype>
#include <cstdint>
#include <deque>
#include <functional>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;
inline constexpr i64 START_FUNDS = 6000;
inline constexpr i64 START_FUEL = 4000;
inline constexpr int MAX_SHIPS = 64;

class EngineError : public std::runtime_error {
public:
    std::string code;
    explicit EngineError(const std::string &value) : std::runtime_error(value), code(value) {}
};

enum class Status { Ready, Deployed, Destroyed };

struct Ship {
    std::string ident;
    std::string cls;
    i64 attack = 0;
    i64 shield = 0;
    i64 speed = 1;
    i64 hull = 0;
    i64 max_hull = 0;
    Status status = Status::Ready;
    i64 sector = 0;
    i64 threat = 0;
    i64 kills = 0;
};

struct SavedState {
    std::vector<Ship> ships;
    i64 funds = START_FUNDS;
    i64 fuel = START_FUEL;
    i64 turn = 0;
};

struct StatusCounts {
    i64 ready = 0;
    i64 deployed = 0;
    i64 destroyed = 0;
    i64 damaged = 0;
};

class Registry {
    std::map<std::string, Ship> ships_;
public:
    void add(const Ship &ship);
    Ship &lookup(const std::string &ident);
    const Ship &lookup(const std::string &ident) const;
    i64 count() const;
    std::vector<Ship> all_ships() const;
    StatusCounts counts() const;
    std::vector<Ship> export_ships() const;
    void import_snapshot(const std::vector<Ship> &rows);
};

class Journal {
    struct Entry { std::string label; SavedState state; };
    std::deque<Entry> entries_;
public:
    void record(const SavedState &state, const std::string &label);
    i64 size() const;
    i64 rewind(i64 steps, const std::function<void(const SavedState &)> &apply);
};

class OperationEngine {
    Registry &registry_;
    Journal &journal_;
    i64 funds_ = START_FUNDS;
    i64 fuel_ = START_FUEL;
    i64 turn_ = 0;
public:
    OperationEngine(Registry &registry, Journal &journal);
    i64 funds() const;
    i64 fuel() const;
    i64 turn() const;
    SavedState capture() const;
    void restore(const SavedState &state);
    void save(const std::string &label);
    std::vector<std::string> register_ship(const std::vector<std::string> &args);
    std::vector<std::string> upgrade_ship(const std::vector<std::string> &args);
    std::vector<std::string> deploy_ship(const std::vector<std::string> &args);
    std::vector<std::string> engage(const std::vector<std::string> &args);
    std::vector<std::string> rollback(const std::vector<std::string> &args);
};

std::vector<std::string> tokenize(const std::string &line);
void split_command(const std::vector<std::string> &tokens, std::string &command, std::vector<std::string> &args);
std::string parse_identifier(const std::string &text, const std::string &code = "ARG");
i64 parse_int(const std::string &text, i64 low, i64 high, const std::string &code = "ARG");
std::map<std::string, std::string> parse_kv(const std::vector<std::string> &tokens,
                                             const std::set<std::string> &allowed);
void require_arity(const std::vector<std::string> &args, std::size_t count);

i64 class_factor(const std::string &cls);
i64 registration_cost(const std::string &cls, i64 attack, i64 shield, i64 speed);
i64 upgrade_cost(const Ship &ship, const std::string &stat, i64 delta);
i64 upgrade_value(const Ship &ship, const std::string &stat, i64 delta);
Ship make_ship(const std::string &ident, const std::string &cls, i64 attack, i64 shield, i64 speed);
std::string status_name(Status status);

std::vector<std::string> apply_filter(const Registry &registry, const std::vector<std::string> &tokens);
std::vector<std::string> evaluate_metrics(const Registry &registry, const OperationEngine &engine);
}
