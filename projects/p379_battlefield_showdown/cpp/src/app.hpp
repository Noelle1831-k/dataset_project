#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
#include <unordered_map>

struct Unit {
    std::string uid;
    char team;
    int hp;
    int maxHp;
    int atk;
    int kills;
    bool alive;
};

struct Snapshot {
    std::vector<Unit> units;
    int damageTotal;
    int capacity;
};

struct Arena {
    int capacity;
    std::vector<Unit> order;
    std::unordered_map<std::string, int> index;
    int damageTotal;
    bool initialized;
};

struct History {
    std::vector<Snapshot> stack;
    int limit;
    History();
    void record(Arena &arena);
    int depth() const;
    void clear();
    int undo(Arena &arena, int count);
};

std::vector<std::string> splitTokens(const std::string &line);
bool parseInt10(const std::string &text, long long &out);
bool parseRanged(const std::string &text, int low, int high, int &out);
std::string parseTeam(const std::string &text, bool &ok);
bool validId(const std::string &text);

bool isAliveUnit(const Unit &unit);
Unit *findUnit(Arena &arena, const std::string &uid);
bool isFullArena(const Arena &arena);
bool insertUnit(Arena &arena, const Unit &unit);
Snapshot takeSnapshot(const Arena &arena);
void applySnapshot(Arena &arena, const Snapshot &snap);
std::vector<std::string> cmdInit(Arena &arena, History &history,
                                 const std::vector<std::string> &tokens);

int damageOf(const Unit &unit);
Unit *pickTarget(Arena &arena, const Unit &attacker);
int applyAttack(Arena &arena, Unit &attacker, Unit &target);
std::vector<std::string> cmdAdd(Arena &arena, History &history,
                                const std::vector<std::string> &tokens);
std::vector<std::string> cmdAct(Arena &arena, History &history,
                                const std::vector<std::string> &tokens);
std::vector<std::string> cmdStep(Arena &arena, History &history,
                                 const std::vector<std::string> &tokens);

std::vector<std::string> cmdUndo(Arena &arena, History &history,
                                 const std::vector<std::string> &tokens);

std::vector<std::string> cmdList(Arena &arena,
                                 const std::vector<std::string> &tokens);
std::vector<std::string> cmdState(Arena &arena,
                                  const std::vector<std::string> &tokens);

bool rankLess(const Unit &left, const Unit &right);
std::vector<Unit> sortedRank(const Arena &arena);
std::vector<std::string> cmdRank(Arena &arena,
                                 const std::vector<std::string> &tokens);

int meanHp(const std::vector<Unit *> &units);
int medianHp(const std::vector<Unit *> &units);
std::string topKiller(const Arena &arena, int &kills);
std::string teamLine(const Arena &arena, char team);
std::vector<std::string> cmdStats(Arena &arena,
                                  const std::vector<std::string> &tokens);

#endif
