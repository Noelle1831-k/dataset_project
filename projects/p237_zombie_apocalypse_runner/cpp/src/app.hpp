#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

struct AppError {
    std::string code;
};

struct Survivor {
    std::string sid;
    std::string charName;
    int zone;
    int hp;
    int maxHp;
    int stam;
    int maxStam;
    int atk;
    int deff;
    int supply;
    int score;
    bool alive;

    Survivor(const std::string &id, const std::string &kind, int place);
    std::string status() const;
    int takeDamage(int amount);
    void heal(int amount);
    void spend(int amount);
    void regen(int amount);
};

struct Snapshot {
    int tick;
    int escaped;
    std::vector<int> threat;
    std::vector<Survivor> rows;
};

struct World {
    int tick;
    int escaped;
    std::vector<Survivor> survivors;
    std::map<std::string, int> index;
    std::vector<int> threat;
    std::vector<Snapshot> snaps;

    World();
    int aliveCount() const;
    Survivor *create(const std::string &sid, const std::string &kind, int place);
    Survivor *find(const std::string &sid);
    Survivor remove(const std::string &sid);
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
int parseInteger(const std::string &token);
int parseZone(const std::string &token);
std::string parseAction(const std::string &token);
std::string parseId(const std::string &token);
std::string upperToken(const std::string &token);
void requireTokens(const std::vector<std::string> &tokens, std::size_t count);
std::string parseCommand(const std::vector<std::string> &tokens);

// store.cpp
bool lookupChar(const std::string &name, int *stats);
int scoreTotal(const World &world);

// mutations.cpp
std::string cmdInit(World &world, const std::vector<std::string> &tokens);
std::string cmdMove(World &world, const std::vector<std::string> &tokens);
std::string cmdAct(World &world, const std::vector<std::string> &tokens);
std::string cmdStep(World &world, const std::vector<std::string> &tokens);
std::string cmdExtract(World &world, const std::vector<std::string> &tokens);

// history.cpp
void pushSnapshot(World &world);
void discardSnapshot(World &world);
std::string cmdUndo(World &world, const std::vector<std::string> &tokens);

// query.cpp
std::string formatState(const Survivor &s);
bool matches(const Survivor &s, int zone, int minimum);
std::vector<const Survivor *> scanZone(const World &world, int zone, int minimum);
std::string cmdState(World &world, const std::vector<std::string> &tokens);
std::string cmdQuery(World &world, const std::vector<std::string> &tokens);

// ranking.cpp
bool rankLess(const Survivor &a, const Survivor &b);
std::vector<const Survivor *> selectTop(const World &world, int k);
std::string cmdRank(World &world, const std::vector<std::string> &tokens);

// analytics.cpp
int medianScore(std::vector<int> scores);
int busiestZone(const std::map<int, int> &zones);
std::string cmdStats(World &world, const std::vector<std::string> &tokens);

#endif
