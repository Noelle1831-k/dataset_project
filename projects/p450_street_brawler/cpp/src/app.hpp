#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

const int MAX_ENTITIES = 48;
const int JOURNAL_LIMIT = 1024;
const int ENERGY_CAP = 120;

struct Entity {
    int slot;
    std::string ident;
    std::string name;
    int maxHp;
    int hp;
    int atk;
    int tier;
    int guard;
    bool used;
    bool alive;
};

struct JournalEntry {
    int kind;
    int slot;
    int hp;
    int guard;
    bool alive;
    bool used;
    int score;
    int energy;
    int damage;
    int hits;
    int defeated;
};

struct World {
    bool initialized;
    int level;
    int maxHp;
    int energy;
    int score;
    int damage;
    int hits;
    int defeated;
    std::vector<Entity> entities;
    std::vector<JournalEntry> journal;
};

// parser.cpp
std::vector<std::string> tokenizeLine(const std::string &line);
bool parseIntStrict(const std::string &text, int &out);
bool isIdentifier(const std::string &text);
bool isName(const std::string &text);
bool expectTokens(const std::vector<std::string> &tokens, int minimum, int maximum);

// store.cpp
World newWorld();
void resetWorld(World &world, int level, int maxHp, int energy);
int freeSlot(World &world);
Entity *findEntity(World &world, const std::string &ident);
Entity *addEntity(World &world, const std::string &ident, const std::string &name,
                  int hp, int atk, int tier);
std::vector<Entity *> aliveEntities(World &world);
int threatOf(const Entity &entity);

// history.cpp
void record(World &world, int kind, int slot);
void restore(World &world, const JournalEntry &entry);
int undo(World &world, int count);
int depth(const World &world);

// mutations.cpp
bool spawn(World &world, const std::string &ident, const std::string &name,
           int hp, int atk, int tier, std::string &error, std::string &line);
bool strike(World &world, const std::string &ident, int combo,
            std::string &error, std::string &line);
bool guardMove(World &world, const std::string &ident, int shield,
               std::string &error, std::string &line);
bool special(World &world, const std::string &ident, const std::string &kind,
             std::string &error, std::string &line);

// query.cpp
std::vector<std::string> runQuery(World &world, const std::string &mode,
                                  const std::string &textArg, int intArg);

// ranking.cpp
std::vector<Entity *> orderEntities(World &world);
std::vector<std::string> rank(World &world, int k);
Entity *topEntity(World &world);

// analytics.cpp
int totalHp(World &world);
int averageHp(World &world);
std::vector<std::string> buildStats(World &world);

// main.cpp
std::vector<std::string> dispatch(World &world, const std::vector<std::string> &tokens);
int main();

#endif
