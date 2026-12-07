#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <string>
#include <vector>

struct CmdError {
    std::string code;
};

struct Fighter {
    std::string id;
    int x;
    int y;
    int hp;
    int armor;
    int kills;
    bool alive;
    std::string weapon;
};

struct Snapshot {
    int width;
    int height;
    int tick;
    int moves;
    int attacks;
    int pickups;
    int damage;
    int kills;
    std::vector<Fighter> fighters;
};

struct Arena {
    bool ready;
    int width;
    int height;
    int tick;
    int moves;
    int attacks;
    int pickups;
    int damage;
    int kills;
    std::vector<Fighter> fighters;

    Arena();
    void reset(int w, int h);
    Fighter *find(const std::string &fid);
    int aliveCount() const;
    int sumHp() const;
    int sumArmor() const;
    std::vector<const Fighter *> living() const;
    Fighter &add(const std::string &fid, int x, int y);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct History {
    std::vector<Snapshot> stack;

    History();
    void clear();
    void push(const Arena &arena);
    int depth() const;
    bool undo(Arena &arena, int n);
};

const int MAX_FIGHTERS = 128;
const int MAX_HP = 100;
const int MAX_ARMOR = 50;
const int START_HP = 100;
const int HISTORY_LIMIT = 64;
const int MAX_UNDO = 16;

int weaponRange(const std::string &name);
int weaponDamage(const std::string &name);
bool isWeaponName(const std::string &name);
int manhattan(int x1, int y1, int x2, int y2);

std::vector<std::string> splitTokens(const std::string &line);
int parseIntStrict(const std::string &tok);
int parseBounded(const std::string &tok, int low, int high);
int parseUint(const std::string &tok);
std::string parseId(const std::string &tok);
void requireArity(const std::vector<std::string> &tokens, std::size_t expected);

std::vector<std::string> doAdd(Arena &arena, History &history, const std::vector<std::string> &args);
std::vector<std::string> doMove(Arena &arena, History &history, const std::vector<std::string> &args);
std::vector<std::string> doAttack(Arena &arena, History &history, const std::vector<std::string> &args);
std::vector<std::string> doPickup(Arena &arena, History &history, const std::vector<std::string> &args);
std::vector<std::string> doUndo(Arena &arena, History &history, const std::vector<std::string> &args);
std::vector<std::string> doQuery(Arena &arena, const std::vector<std::string> &args);
std::vector<std::string> doStats(const Arena &arena);

bool rankLess(const Fighter &a, const Fighter &b);
std::vector<const Fighter *> topK(const std::vector<Fighter> &fighters, int limit);
std::string weaponLeader(const Arena &arena);

#endif
