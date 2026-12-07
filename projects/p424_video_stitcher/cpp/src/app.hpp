#ifndef APP_HPP
#define APP_HPP

#include <string>
#include <vector>
#include <cstdio>
#include <cstdlib>
#include <cmath>

struct Clip {
    std::string id;
    std::string src;
    int dur;
    int tier;
    int trans;
};

struct Frame {
    std::vector<Clip> clips;
    std::string kind;
    std::string tag;
};

struct Store {
    std::vector<Clip> clips;
    int version;
};

struct History {
    std::vector<Frame> frames;
    int limit;
};

// parser.cpp
std::vector<std::string> tokenize(const std::string &line);
bool isIdent(const std::string &text);
bool parseUint(const std::string &text, long long lo, long long hi, int *out);
bool parseDur(const std::string &text, int *out);
bool parseTier(const std::string &text, int *out);
bool parseTrans(const std::string &text, int *out);
std::string parseClipRecord(const std::vector<std::string> &fields, Clip *out);
std::string parseSliceArgs(const std::vector<std::string> &args, int *start, int *count);
std::string err(const std::string &code);

// store.cpp
void storeInit(Store *st);
int storeIndexOf(const Store *st, const std::string &cid);
int storeAdd(Store *st, const Clip &clip);
int storeRemove(Store *st, const std::string &cid);
int storeMove(Store *st, const std::string &cid, int pos);
int clipBase(const Clip &clip);
int overlapOf(const Clip &left, const Clip &right);
int costAt(const Store *st, int pos);
int totalOverlap(const Store *st);

// mutations.cpp
std::string cmdAdd(Store *st, History *hist, const std::vector<std::string> &args);
std::string cmdImport(Store *st, History *hist, const std::vector<std::string> &args);
std::string cmdSet(Store *st, History *hist, const std::vector<std::string> &args);
std::string cmdDel(Store *st, History *hist, const std::vector<std::string> &args);
std::string cmdMove(Store *st, History *hist, const std::vector<std::string> &args);

// history.cpp
void histInit(History *hist, int limit);
void histPush(History *hist, const Store *st, const std::string &kind, const std::string &tag);
std::string histUndo(History *hist, Store *st);
int histDepth(const History *hist);
void histClear(History *hist);
int replayForward(Store *st, const std::string &kind, const std::string &tag, std::vector<std::string> *log);
int trimHistory(History *hist, int keep);

// query.cpp
bool matchClip(const Clip &clip, const std::string &kind, int arg, const std::string &src);
std::string cmdQuery(const Store *st, const std::vector<std::string> &args);
std::string cmdList(const Store *st, int start, int count);

// ranking.cpp
int rankValue(const Clip &clip, const std::string &key, int cost);
bool rankAscending(const std::string &key);
std::string cmdRank(const Store *st, const std::vector<std::string> &args);
std::string bestCostId(const Store *st);

// analytics.cpp
std::string cmdStats(const Store *st);
int lowerMedian(const std::vector<Clip> &clips);
std::vector<std::string> formatReport(const Store *st);

#endif
