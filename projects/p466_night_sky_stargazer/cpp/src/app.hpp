#pragma once

#include <cstddef>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

struct Star {
    std::string sid;
    std::string name;
    std::string cons;
    long long mag;
    long long ra;
    long long dec;
};

struct Action {
    std::string kind;
    Star star;
    Star previous;
    bool hasPrevious;
};

struct Store {
    std::map<std::string, Star> stars;
    std::vector<Action> journal;
    std::map<std::string, std::vector<std::string> > consCache;
    bool cacheValid;
    Store();
};

struct Stats {
    long long count;
    long long total;
    long long mean;
    long long median;
    std::string brightest;
    std::string faintest;
};

const int ID_MAX_LEN = 32;
const int NAME_MAX_LEN = 48;
const int CONS_MAX_LEN = 24;

std::vector<std::string> tokenize(const std::string &line);
bool validToken(const std::string &text, std::size_t limit);
bool parseIntStrict(const std::string &text, long long &out);
bool inRange(long long value, long long low, long long high);

Star *storeGet(Store &store, const std::string &sid);
void storePut(Store &store, const Star &star);
bool storeDrop(Store &store, const std::string &sid);
std::vector<std::string> idsFor(Store &store, const std::string &cons);

std::string applyAdd(Store &store, const std::vector<std::string> &tokens);
std::string applyUpdate(Store &store, const std::vector<std::string> &tokens);
std::string applyDelete(Store &store, const std::vector<std::string> &tokens);

long long journalPending(const Store &store);
long long undoJournal(Store &store, long long count);

std::vector<Star> listRange(Store &store, const std::string &cons,
                            long long low, long long high);
long long zoomBox(Store &store, long long ra0, long long ra1,
                  long long dec0, long long dec1, std::string &label);

long long rankKeyValue(const Star &star, const std::string &key);
bool rankKeyKnown(const std::string &key);
std::vector<Star> topK(Store &store, long long k, const std::string &key);

Stats summarize(Store &store, const std::string &cons);

bool dispatchLine(Store &store, const std::string &line);
