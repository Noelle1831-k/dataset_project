#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <map>
#include <string>
#include <vector>

namespace mon {

constexpr long long MAX_ID = 1000000000LL;
constexpr long long MAX_BYTES = 1000000000LL;
constexpr long long MAX_PORT = 65535LL;
constexpr long long MAX_FLAGS = 15LL;
constexpr long long MAX_COUNT = 1000000LL;
constexpr int HISTORY_LIMIT = 128;

constexpr int FLAG_INBOUND = 1;
constexpr int FLAG_AUTHFAIL = 2;
constexpr int FLAG_EXTERNAL = 4;
constexpr int FLAG_BULK = 8;

struct Flow {
    int id;
    std::string src;
    std::string dst;
    int port;
    long long bytes;
    int flags;
};

struct MutationResult {
    std::string error;
    int id;
    int score;
};

struct UndoResult {
    std::string error;
    std::string op;
    int id;
    int score;
};

struct JournalEntry {
    std::string op;
    int id;
    long long bytes;
    int flags;
    Flow snapshot;
};

struct Journal {
    std::vector<JournalEntry> stack;
};

struct Store {
    std::map<int, Flow> flows;
    long long order;
};

std::vector<std::string> tokenize(const std::string &line);
bool isName(const std::string &text);
bool parseStrictInt(const std::string &text, long long &value);
bool parseBounded(const std::vector<std::string> &tokens, size_t index, long long low, long long high, long long &value);
std::string classifyError(const std::vector<std::string> &tokens, size_t index, long long low, long long high);

Flow makeFlow(int id, const std::string &src, const std::string &dst, int port, long long bytes, int flags);
int volumeComponent(long long bytes);
int riskScore(const Flow &flow);
std::string riskBand(int score);

void storeInit(Store &store);
bool storeHas(const Store &store, int id);
Flow *storeGet(Store &store, int id);
const Flow *storeGetConst(const Store &store, int id);
void storeInsert(Store &store, const Flow &flow);
bool storeRemove(Store &store, int id);
std::vector<Flow> storeAll(const Store &store);
std::vector<int> storeIds(const Store &store);

MutationResult addFlow(Store &store, Journal &journal, const std::vector<std::string> &tokens);
MutationResult updateFlow(Store &store, Journal &journal, const std::vector<std::string> &tokens);
MutationResult deleteFlow(Store &store, Journal &journal, const std::vector<std::string> &tokens);

void journalAdd(Journal &journal, const Flow &flow);
void journalUpdate(Journal &journal, int id, long long bytes, int flags);
void journalDelete(Journal &journal, const Flow &flow);
UndoResult journalUndo(Journal &journal, Store &store);

std::vector<std::string> showFlow(Store &store, const std::vector<std::string> &tokens);
std::vector<std::string> filterFlows(Store &store, const std::vector<std::string> &tokens);

std::vector<std::string> topFlows(Store &store, const std::vector<std::string> &tokens);

long long lowerMedian(std::vector<long long> &values);
std::string statReport(Store &store);

std::vector<std::string> dispatch(Store &store, Journal &journal, const std::vector<std::string> &tokens);
int runStream();

}  // namespace mon

#endif
