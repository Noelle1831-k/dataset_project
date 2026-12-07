#ifndef P447_APP_HPP
#define P447_APP_HPP

#include <cstddef>
#include <string>
#include <vector>

struct Fighter {
    int id;
    std::string role;
    int hp;
    int ammo;
    int power;
    int score;
    Fighter();
    Fighter(int ident, const std::string &roleName, int hitPoints, int rounds, int strength);
};

struct Game {
    bool active;
    int capacity;
    std::string mode;
    std::vector<Fighter> fighters;
    int shots;
    int hits;
    int misses;
    int kills;
    int civilianHits;
    Game();
    void reset(int cap, const std::string &gameMode);
    Fighter *find(int ident);
    bool insert(const Fighter &fighter);
    bool remove(int ident);
    int count() const;
    int roleCount(const std::string &roleName) const;
};

struct Snapshot {
    std::string label;
    Game game;
};

struct History {
    std::vector<Snapshot> snapshots;
    void clear();
    void push(const Game &game, const std::string &label);
    std::string undo(Game &game);
    int depth() const;
};

struct WeaponSpec {
    int cost;
    int baseDamage;
    int accuracyBonus;
    int minRange;
    int maxRange;
    int optimalRange;
};

struct RoleCounts {
    int cowboys;
    int outlaws;
    int civilians;
};

bool toInt(const std::string &text, int &value);
bool bounded(const std::string &text, int low, int high, int &value);
bool parseRole(const std::string &text, std::string &role);
bool parseMode(const std::string &text, std::string &mode);
bool parseWeapon(const std::string &text, std::string &weapon);
WeaponSpec weaponStats(const std::string &name);

std::vector<const Fighter *> living(const Game &game);
std::vector<const Fighter *> filtered(const Game &game, const std::string &role);
RoleCounts roleCounts(const Game &game);
int totalHp(const Game &game);

std::vector<const Fighter *> ranked(const Game &game, int limit, const std::string &role);
std::string renderRank(const Game &game, int limit, const std::string &role);

int averageHp(const Game &game);
int topScore(const Game &game);
std::string statsLine(const Game &game);

std::string addCommand(Game &game, History &history, const std::vector<std::string> &args);
std::string trainCommand(Game &game, History &history, const std::vector<std::string> &args);
std::string shootCommand(Game &game, History &history, const std::vector<std::string> &args);

std::string dispatch(Game &game, History &history, const std::vector<std::string> &parts);

#endif
