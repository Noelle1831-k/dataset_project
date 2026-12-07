#pragma once
#include <algorithm>
#include <cctype>
#include <cstdint>
#include <deque>
#include <initializer_list>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

namespace engine {
using i64 = long long;

enum class Status { Ok, BadArg, NotFound, Empty };
struct BadArg {};

struct Monster {
    i64 id = 0;
    std::string name;
    std::string element;
    i64 hp = 0;
    i64 atk = 0;
    i64 defense = 0;
    i64 reward = 0;
    int defeated = 0;
};

struct Pair {
    std::string key;
    std::string value;
};

struct Parsed {
    std::string verb;
    std::vector<Pair> pairs;
    bool has(const std::string &key) const;
    const std::string &get(const std::string &key) const;
};

struct Registry {
    std::vector<Monster> items;
    i64 earned = 0;
    Monster *find(i64 id);
    bool add(const Monster &monster);
    std::vector<const Monster *> all() const;
    i64 size() const;
    i64 defeatedCount() const;
    std::vector<Monster> snapshot() const;
    void restore(const std::vector<Monster> &snapshot);
};

struct Journal {
    std::deque<std::vector<Monster>> snapshots;
    void record(const Registry &reg);
    void dropLast();
    std::string rollback(Registry &reg, i64 count);
};

i64 decodeInt(const std::string &text);
Parsed parseLine(const std::string &line);
void exactShape(const Parsed &parsed, std::initializer_list<const char *> keys);
std::string tierOf(i64 reward);
Monster buildMonster(const Parsed &parsed);
std::string monsterLine(const Monster &monster);

std::vector<std::string> opRegister(Registry &reg, const Parsed &parsed);
std::vector<std::string> opUpdate(Registry &reg, const Parsed &parsed);
std::vector<std::string> opDefeat(Registry &reg, const Parsed &parsed);
std::vector<std::string> filterRecords(const Registry &reg, const Parsed &parsed);
std::string reportLine(const Registry &reg);
}
