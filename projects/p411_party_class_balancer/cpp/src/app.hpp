#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>

const int MAX_ID = 16;
const int MAX_CLASSES = 15;

struct ClassRec {
    std::string id;
    std::string role;
    long long power;
    long long cost;
    long long synergy;
};

struct Store {
    std::vector<ClassRec> items;
    ClassRec *get(const std::string &ident);
    void put(const ClassRec &rec);
    bool remove(const std::string &ident);
    int count() const;
    std::vector<ClassRec> ordered() const;
};

struct HistoryEntry {
    std::string action;
    std::string ident;
    ClassRec snapshot;
    bool hasSnapshot;
};

struct History {
    std::vector<HistoryEntry> entries;
};

std::vector<std::string> tokenize(const std::string &line);
bool parseInteger(const std::string &text, long long low, long long high, long long &out);
bool validId(const std::string &text);
bool validRole(const std::string &text);

void historyPush(History &history, const std::string &action, const ClassRec &rec, bool hasSnapshot);
bool historyPop(History &history, HistoryEntry &out);
std::string handleUndo(Store &store, History &history);

std::string handleClass(Store &store, History &history, const std::vector<std::string> &tokens);
std::string handleRemove(Store &store, History &history, const std::vector<std::string> &tokens);
bool mutate(Store &store, History &history, const std::vector<std::string> &tokens, std::string &out);

std::vector<ClassRec> selectRole(const std::vector<ClassRec> &items, const std::string &role);
int countRole(const std::vector<ClassRec> &items, const std::string &role);
std::string listRecords(const Store &store, const std::vector<std::string> &tokens);

long long rating(const ClassRec &rec);
long long roleBonus(int distinct);
std::string topRecords(const Store &store, const std::vector<std::string> &tokens);
std::string bestParty(const Store &store, const std::vector<std::string> &tokens);

struct Totals {
    long long power;
    long long cost;
    long long synergy;
};

Totals collectTotals(const std::vector<ClassRec> &items);
long long averagePower(const std::vector<ClassRec> &items, long long total);
const ClassRec *bestById(const std::vector<ClassRec> &items);
std::string statsLine(const Store &store);

#endif
