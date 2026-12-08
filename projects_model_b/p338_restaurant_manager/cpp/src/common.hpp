#pragma once
#include <algorithm>
#include <cstdint>
#include <exception>
#include <initializer_list>
#include <iostream>
#include <map>
#include <numeric>
#include <optional>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

namespace engine {
using i64 = long long;
using Tokens = std::vector<std::string>;
using Pairs = std::map<std::string, std::string>;

enum class Status { Ok, BadArg, NotFound, Empty, Duplicate, NoInit, Range, Syntax, Policy };

struct Error : std::exception {
    std::string code;
    explicit Error(std::string value) : code(std::move(value)) {}
    const char *what() const noexcept override { return code.c_str(); }
};

struct Staff {
    std::string id;
    i64 skill = 0;
    i64 wage = 0;
};

struct MenuItem {
    std::string id;
    i64 price = 0;
    i64 cost = 0;
    i64 quality = 0;
    i64 sold = 0;
    i64 revenue = 0;
    i64 foodCost = 0;
};

struct Game {
    bool initialized = false;
    i64 budget = 0;
    i64 seats = 0;
    i64 reputation = 500;
    i64 tick = 0;
    i64 revenue = 0;
    i64 cost = 0;
    i64 served = 0;
    i64 turned = 0;
    std::vector<Staff> staff;
    std::vector<MenuItem> menu;
};

namespace lex {
Tokens tokenize(const std::string &line);
Pairs parsePairs(const Tokens &tokens);
void onlyKeys(const Pairs &pairs, std::initializer_list<const char *> allowed);
i64 parseInteger(const std::string &value);
i64 bounded(const Pairs &pairs, const std::string &key, i64 low, i64 high);
}

Game resetGame(i64 budget, i64 seats);
Game uninitializedGame();
i64 clampReputation(i64 value);
Staff makeStaff(const std::string &id, i64 skill, i64 wage);
MenuItem makeMenu(const std::string &id, i64 price, i64 cost, i64 quality);

class Repository {
    Game &game_;
public:
    explicit Repository(Game &game) : game_(game) {}
    Staff *findStaff(const std::string &id);
    MenuItem *findMenu(const std::string &id);
    void addStaff(const std::string &id, i64 skill, i64 wage);
    void addMenu(const std::string &id, i64 price, i64 cost, i64 quality);
    void removeStaff(const std::string &id);
    void removeMenu(const std::string &id);
    i64 wages() const;
    i64 skillTotal() const;
};

class Journal {
    i64 budget_ = 0;
    i64 seats_ = 0;
    bool active_ = false;
    std::vector<Tokens> events_;
public:
    void start(i64 budget, i64 seats);
    void record(const Tokens &tokens);
    i64 rollback(i64 count);
    std::pair<i64, i64> baseline() const;
    const std::vector<Tokens> &events() const { return events_; }
};

class OperationEngine {
    Game game_;
    i64 parseCount(const Tokens &tokens) const;
    std::string applyInit(const Tokens &tokens, Journal &journal);
    std::string applyStaff(const Tokens &tokens, Journal &journal, bool record);
    std::string applyMenu(const Tokens &tokens, Journal &journal, bool record);
    std::string applyStep(const Tokens &tokens, Journal &journal, bool record);
    std::string applyRollback(const Tokens &tokens, Journal &journal);
    void restore(Journal &journal);
public:
    OperationEngine() : game_(uninitializedGame()) {}
    std::string handle(const Tokens &tokens, Journal &journal, bool record = true);
    const Game &game() const { return game_; }
};

using Ranking = std::vector<std::pair<std::string, i64>>;
i64 menuValue(const MenuItem &item, const std::string &key);
Ranking topMenu(const std::vector<MenuItem> &menu, const std::string &key, i64 limit);
std::vector<std::string> filterMenu(const std::vector<MenuItem> &menu, i64 low, i64 high);
std::vector<std::string> filterStaff(const std::vector<Staff> &staff, i64 low, i64 high);

i64 meanValue(const std::vector<i64> &values);
i64 medianValue(std::vector<i64> values);
std::string renderSummary(const Game &game);
std::string renderTop(const std::vector<MenuItem> &menu, const std::string &key, i64 limit);
std::string renderFilter(const Game &game, const std::string &kind, i64 low, i64 high);
} // namespace engine
