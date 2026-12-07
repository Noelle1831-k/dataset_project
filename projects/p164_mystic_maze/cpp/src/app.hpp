#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MAX_CHAMBERS = 64;
const int MAX_HEROES = 8;
const int MAX_HISTORY = 64;
const int ITEM_COUNT = 3;
const int INT_CAP = 1000000000;

struct Hero {
    int id;
    int atk;
    int def;
    int hp;
    int maxhp;
    int pos;
    int score;
    int alive;
    int bag[ITEM_COUNT];
};

struct Chamber {
    int danger;
    int loot;
    int item;
    int cleared;
};

struct GameState {
    bool inited;
    int n;
    Chamber chambers[MAX_CHAMBERS];
    Hero heroes[MAX_HEROES];
    int heroCount;
    int lootTotal;
    int moves;
};

struct History {
    GameState slots[MAX_HISTORY];
    int count;
};

void splitTokens(const string &line, vector<string> &tokens);
bool parseInteger(const string &text, int &value);
bool arityOk(const vector<string> &args, int expected);
bool parseCommand(const vector<string> &tokens, string &name, vector<string> &args);
bool itemIndex(const string &text, int &slot);
string itemName(int slot);

void initState(GameState &state);
bool initMaze(GameState &state, int n);
Hero *findHero(GameState &state, int heroId);
bool addHero(GameState &state, int heroId, int atk, int defense, int hp);
int clampPosition(const GameState &state, int pos);
int countCleared(const GameState &state);
int livingHp(const GameState &state);

void pushHistory(History &hist, const GameState &state);
int rollback(History &hist, GameState &state, int count);

int chamberAt(const GameState &state, int pos);
int trapDamage(const GameState &state, int pos, int defense);
int dangerSum(const GameState &state);
int medianDanger(const GameState &state);
int aliveCount(const GameState &state);
int topHeroId(const GameState &state);

bool heroLess(const Hero *a, const Hero *b);
vector<const Hero *> orderHeroes(const GameState &state);
vector<string> cmdRank(const GameState &state, const vector<string> &args);

vector<string> cmdInit(GameState &state, const vector<string> &args);
vector<string> cmdSpawn(GameState &state, History &hist, const vector<string> &args);
vector<string> cmdMove(GameState &state, History &hist, const vector<string> &args);
vector<string> cmdFight(GameState &state, History &hist, const vector<string> &args);
vector<string> cmdUse(GameState &state, History &hist, const vector<string> &args);
vector<string> cmdStats(const GameState &state, const vector<string> &args);

vector<string> cmdUndo(GameState &state, History &hist, const vector<string> &args);
vector<string> dispatch(GameState &state, History &hist, const string &name,
                        const vector<string> &args);

#endif
