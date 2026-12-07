#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

struct Alien {
    std::string ident;
    int lane;
    int distance;
    int hp;
    int threat;
    int speed;

    Alien(const std::string &id, int lane_value, int dist_value,
          int hp_value, int threat_value, int speed_value);
};

struct Game {
    bool initialized;
    int base;
    int energy;
    int ammo;
    int capacity;
    std::vector<Alien> aliens;
    int kills;
    int breaches;
    int score;
    bool over;

    Game();
    void reset(int energy_value, int ammo_value, int capacity_value);
    Alien *find(const std::string &ident);
    const Alien *find(const std::string &ident) const;
    void add(const Alien &alien);
    bool remove(const std::string &ident);
};

struct Snapshot {
    int base;
    int energy;
    int ammo;
    int capacity;
    std::vector<Alien> aliens;
    int kills;
    int breaches;
    int score;
    bool over;
};

class UndoStack {
public:
    explicit UndoStack(int limit_value);
    void clear();
    Snapshot capture(const Game &game) const;
    void push(const Snapshot &snapshot);
    bool undo(Game &game);
    std::size_t depth() const;

private:
    int limit;
    std::vector<Snapshot> items;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &token, int low, int high, int &out);
bool parsePower(const std::string &token, int &out);
bool validId(const std::string &token);
std::string commandName(const std::vector<std::string> &tokens);

std::string initialize(Game &game, const std::vector<std::string> &tokens);
std::string deploy(Game &game, const std::vector<std::string> &tokens);
std::string fire(Game &game, const std::vector<std::string> &tokens);
std::string advance(Game &game, const std::vector<std::string> &tokens);

std::string undo(Game &game, UndoStack &stack);

std::vector<const Alien *> orderById(const std::vector<Alien> &aliens);
std::vector<const Alien *> rankTop(const std::vector<Alien> &aliens, int limit);
int threatBand(const Alien &alien);
int highestThreat(const std::vector<Alien> &aliens);

std::string alienLine(const Alien &alien);
std::string emit(const std::vector<const Alien *> &aliens);
std::string query(const Game &game, const std::vector<std::string> &tokens);

int meanDistance(const std::vector<Alien> &aliens);
int medianDistance(const std::vector<Alien> &aliens);
std::string buildStats(const Game &game);

std::size_t activeCount(const Game &game);
std::vector<const Alien *> findLane(const Game &game, int lane);

#endif
