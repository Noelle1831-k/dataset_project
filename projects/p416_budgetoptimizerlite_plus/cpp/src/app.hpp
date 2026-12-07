#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <cstring>
#include <map>
#include <string>
#include <utility>
#include <vector>

struct Entity {
    std::string eid;
    std::string kind;
    std::string cat;
    long long amount;
    int day;
};

struct Rec {
    std::string op;
    Entity ent;
    std::string cat;
    long long oldLimit;
    int had;
};

struct Store {
    std::map<std::string, Entity> items;
    std::map<std::string, long long> limits;
    std::vector<Rec> history;
};

struct ListResult {
    const char *err;
    std::vector<std::string> lines;
};

struct RankResult {
    const char *err;
    std::vector<std::string> lines;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInt(const std::string &tok, long long &out);
bool validId(const std::string &text);
bool validCategory(const std::string &text);
bool parseKind(const std::string &tok, std::string &out);
bool parseAmount(const std::string &tok, long long &out);
bool parseDay(const std::string &tok, int &out);
bool parseLimit(const std::string &tok, long long &out);
bool parseBound(const std::string &tok, long long &out);

Entity *storeFind(Store &s, const std::string &eid);
bool storeInsert(Store &s, const Entity &ent);
bool storeRemove(Store &s, const std::string &eid);
long long limitOf(const Store &s, const std::string &cat);
bool setLimit(Store &s, const std::string &cat, long long cents);

void histPushAdd(Store &s, const Entity &ent);
void histPushUpdate(Store &s, const Entity &before);
void histPushDel(Store &s, const Entity &before);
void histPushLimit(Store &s, const std::string &cat, long long old, bool had);
int histDepth(const Store &s);
int histUndo(Store &s, int n);

const char *doAdd(Store &s, const std::vector<std::string> &toks);
const char *doUpdate(Store &s, const std::vector<std::string> &toks);
const char *doDel(Store &s, const std::vector<std::string> &toks);
const char *doLimit(Store &s, const std::vector<std::string> &toks);

ListResult runList(Store &s, const std::vector<std::string> &toks);
RankResult runRank(Store &s, const std::vector<std::string> &toks);
std::vector<std::string> reportLines(Store &s);

#endif
