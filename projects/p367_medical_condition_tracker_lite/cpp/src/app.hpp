#ifndef APP_HPP
#define APP_HPP

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#include <map>
#include <string>
#include <vector>

const int NAME_LIMIT = 40;
const int SEV_MIN = 0;
const int SEV_MAX = 10;
const int DUR_MIN = 0;
const int DUR_MAX = 100000;

struct LogEntry {
    int severity;
    int duration;
    std::string symptom;
};

struct Condition {
    int id;
    std::string name;
    int severity;
    int duration;
    std::string symptom;
    std::string status;
    std::vector<LogEntry> logs;
};

struct Store {
    std::map<int, Condition> items;
    std::map<std::string, int> byName;
    int nextId;
};

struct Snapshot {
    std::map<int, Condition> items;
    std::map<std::string, int> byName;
    int nextId;
};

struct History {
    std::vector<std::pair<std::string, Snapshot> > entries;
    int limit;
    int applied;
};

struct Result {
    bool ok;
    std::vector<std::string> lines;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool isToken(const std::string &text);
bool parseStrictInt(const std::string &text, int lo, int hi, int &out);
bool parsePositive(const std::string &text, int &out);
std::string parseFilter(const std::string &text, bool &valid);

Result makeErr(const std::string &code);
Result makeOk(const std::vector<std::string> &lines);

// store.cpp
void storeReset(Store &store);
bool storeNameTaken(const Store &store, const std::string &name);
Condition *storeFind(Store &store, int cid);
void storeInsert(Store &store, const Condition &cond);
bool storeRemove(Store &store, int cid);
std::vector<Condition *> storeSelected(Store &store, const std::string &mode);
Snapshot storeSnapshot(Store &store);
void storeRestore(Store &store, const Snapshot &snap);

// mutations.cpp
Result handleAdd(Store &store, History &history, const std::vector<std::string> &tokens);
Result handleLog(Store &store, History &history, const std::vector<std::string> &tokens);
Result handleUpdate(Store &store, History &history, const std::vector<std::string> &tokens);
Result handleResolve(Store &store, History &history, const std::vector<std::string> &tokens);
Result handleDel(Store &store, History &history, const std::vector<std::string> &tokens);

// history.cpp
void historyRecord(Store &store, History &history, const std::string &command);
int historyDepth(const History &history);
Result historyUndo(Store &store, History &history, const std::vector<std::string> &tokens);

// query.cpp
std::string formatRow(const Condition &cond);
Result handleList(Store &store, History &history, const std::vector<std::string> &tokens);
Result handleTrend(Store &store, History &history, const std::vector<std::string> &tokens);

// ranking.cpp
int rankCompare(const Condition &a, const Condition &b);
Result handleRank(Store &store, History &history, const std::vector<std::string> &tokens);
Condition *bestCondition(std::vector<Condition *> &rows);

// analytics.cpp
Result handleStats(Store &store, History &history, const std::vector<std::string> &tokens);

// main.cpp
Result dispatch(Store &store, History &history, const std::vector<std::string> &tokens);

#endif
