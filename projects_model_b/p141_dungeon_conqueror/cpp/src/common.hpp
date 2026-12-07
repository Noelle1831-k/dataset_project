#ifndef DUNGEON_COMMON_HPP
#define DUNGEON_COMMON_HPP

#include <algorithm>
#include <cmath>
#include <cctype>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

namespace engine {

using i64 = long long;

constexpr i64 kMaxHeroes = 32;
constexpr i64 kMaxDepth = 40;
constexpr i64 kMaxSnapshots = 64;
constexpr i64 kHpFloor = 1;

enum class Status { Ok, BadArg, NotFound, Limit, State, Syntax, Empty };

struct Pair {
    std::string key;
    std::string value;
};

struct Hero {
    i64 hid = 0;
    std::string name;
    std::string klass;
    i64 hp = 0;
    i64 maxhp = 0;
    i64 gold = 0;
    i64 depth = 0;
    i64 score = 0;
};

struct Frame {
    std::vector<Hero> rows;
    i64 nextId = 1;
    i64 depth = 10;
};

struct Registry {
    std::map<i64, Hero> heroes;
    i64 nextId = 1;
    i64 depth = 10;

    void clear(i64 dungeonDepth);
    Hero *add(const std::string &name, const std::string &klass);
    Hero *get(i64 hid);
    bool remove(i64 hid);
    std::vector<Hero *> all();
    i64 count() const;
    i64 totalGold() const;
    bool isFull() const;
    Frame exportFrame() const;
    void loadFrame(const Frame &frame);
};

struct Journal {
    std::map<i64, Frame> frames;
    i64 seq = 0;

    void reset(const Frame &frame);
    i64 bump(const Frame &frame);
    bool has(i64 target) const;
    const Frame *restore(i64 target);
    i64 size() const;
};

struct Outcome {
    Status status = Status::Ok;
    std::vector<std::string> lines;
};

// lexer.cpp
std::string toUpper(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
Status parsePairs(const std::vector<std::string> &args, std::vector<Pair> &out);
Status parseInt(const std::string &raw, i64 &out);
Status parseEnum(const std::string &raw, std::string &out);
bool inRange(i64 value, i64 low, i64 high);
bool keysAllowed(const std::vector<Pair> &pairs, std::initializer_list<const char *> allowed);
bool keysRequired(const std::vector<Pair> &pairs, std::initializer_list<const char *> required);
const std::string *lookup(const std::vector<Pair> &pairs, const char *key);
std::string num(i64 value);

// domain.cpp
bool isClass(const std::string &klass);
i64 classBaseHp(const std::string &klass);
i64 classBaseAttack(const std::string &klass);
Hero buildHero(i64 hid, const std::string &name, const std::string &klass);
i64 monsterPower(i64 depth, i64 hid);
i64 attackValue(const Hero &hero, i64 power);
i64 clampHp(i64 hp);
std::string heroLine(const Hero &hero);
std::string matchLine(const Hero &hero);

// search.cpp
std::vector<Hero *> topK(Registry &registry, i64 k);
Outcome renderFilter(Registry &registry, const std::vector<Pair> &pairs);
Outcome renderBoard(Registry &registry, const std::vector<Pair> &pairs);

// metrics.cpp
std::vector<i64> scoreValues(const std::vector<Hero *> &heroes);
i64 meanOf(const std::vector<i64> &vals);
i64 medianOf(const std::vector<i64> &vals);
i64 p90Of(const std::vector<i64> &vals);
i64 outlierCount(const std::vector<i64> &vals);
Outcome renderState(Registry &registry, i64 seq);
Outcome renderCount(Registry &registry, i64 seq);
Outcome renderStats(Registry &registry);

// ops.cpp
struct Engine {
    Registry registry;
    Journal journal;
    bool started = false;

    Outcome apply(const std::string &verb, const std::vector<Pair> &pairs);

private:
    Outcome handleInit(const std::vector<Pair> &pairs);
    Outcome handleRegister(const std::vector<Pair> &pairs);
    Outcome handleExplore(const std::vector<Pair> &pairs);
    Outcome handleFight(const std::vector<Pair> &pairs);
    Outcome handleLoot(const std::vector<Pair> &pairs);
    Outcome handleRollback(const std::vector<Pair> &pairs);
    Outcome handleReport(const std::vector<Pair> &pairs);
    std::vector<std::string> withAlert(const Hero &hero, std::vector<std::string> lines);
};

}  // namespace engine

#endif
