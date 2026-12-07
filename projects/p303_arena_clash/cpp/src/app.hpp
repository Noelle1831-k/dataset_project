#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

const int CAPACITY = 64;
const int UNDO_LIMIT = 128;
const int FLAG_ZONE = 4;
const int MAX_HP = 9999;

struct Fighter {
    int id;
    std::string team;
    int maxhp;
    int hp;
    int atk;
    int armor;
    int speed;
    int zone;
    int score;
    int elims;
    int guards;
};

struct Snapshot {
    std::string mode;
    int tick;
    int budget;
    int flag;
    int redCaps;
    int blueCaps;
    int totalDmg;
    std::vector<Fighter> fighters;
};

struct Store {
    std::string mode;
    int tick;
    int budget;
    int flag;
    int redCaps;
    int blueCaps;
    int totalDmg;
    std::vector<Fighter> fighters;

    Store();
    void reset();
    Fighter *find(int fid);
    bool append(const Fighter &unit);
    int aliveCount(const std::string &team) const;
    int teamScore(const std::string &team) const;
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct History {
    std::vector<Snapshot> stack;
    int limit;

    explicit History(int cap);
    void push(const Snapshot &snap);
    int depth() const;
    bool pop(Snapshot &out);
};

struct ParseResult {
    bool ok;
    int value;
};

struct WordResult {
    bool ok;
    std::string value;
};

Fighter makeFighter(int fid, const std::string &team, int hp, int atk, int armor, int speed);
std::vector<std::string> tokenize(const std::string &line);
ParseResult parseInteger(const std::string &text, int low, int high);
ParseResult parseId(const std::string &text);
WordResult parseTeam(const std::string &text);
WordResult parseMode(const std::string &text);
std::string upperWord(const std::string &text);
std::string err(const std::string &code);

std::vector<std::string> doInit(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> doAdd(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> doAct(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> doTick(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> doUndo(Store &st, History &hist, const std::vector<std::string> &toks);
std::vector<std::string> doQuery(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> doState(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> doRank(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> doStats(Store &st, const std::vector<std::string> &toks);
std::vector<std::string> dispatch(Store &st, History &hist, const std::vector<std::string> &toks);

#endif
