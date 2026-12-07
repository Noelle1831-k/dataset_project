#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

constexpr long long MAX_ENEMY = 10000;
constexpr long long MAX_SKILLS = 100;
constexpr long long MAX_TIME = 10000;
constexpr long long MIN_TIME = 1;
constexpr long long MAX_LIMIT = 10000;
constexpr long long MAX_UNDO = 10000;

struct QuestParams {
    long long enemy;
    long long skills;
    long long limit;
};

struct Snapshot {
    long long enemy;
    long long skills;
    long long timeLimit;
    long long revision;
};

struct Quest {
    std::string qid;
    long long enemy;
    long long skills;
    long long timeLimit;
    long long revision;
    bool deleted;
    Quest();
    Quest(const std::string &id, long long e, long long s, long long t);
    Snapshot snapshot() const;
    void restore(const Snapshot &snap);
};

struct Store {
    std::map<std::string, Quest> items;
    std::size_t totalCreated;
    Store();
    void reset();
    void add(const Quest &quest);
    Quest *find(const std::string &qid);
    Quest *findActive(const std::string &qid);
    std::vector<Quest> active();
    bool markDeleted(const std::string &qid, bool flag);
    bool drop(const std::string &qid);
    std::size_t size() const;
};

struct Record {
    std::string op;
    std::string qid;
    Snapshot snap;
};

struct RankEntry {
    long long difficulty;
    const Quest *quest;
};

struct QueryFilters {
    bool ok;
    std::string error;
    std::string grade;
    long long low;
    long long high;
    long long limit;
};

struct StatsReport {
    long long count;
    long long total;
    long long mean;
    long long median;
    long long high;
    long long low;
    long long histogram[5];
};

std::vector<std::string> splitLine(const std::string &line);
bool parseUInt(const std::string &token, long long &out);
bool validId(const std::string &token);
bool inRangeLL(long long value, long long low, long long high);
bool parseQuestParams(const std::vector<std::string> &tokens, QuestParams &out);
bool paramsInRange(const QuestParams &params);

extern const std::vector<std::string> GRADES;
long long computeDifficulty(const Quest &quest);
std::string gradeOf(long long difficulty);
int gradeIndex(const std::string &name);
void rankEntries(std::vector<RankEntry> &entries, long long limit);
void cmdRate(Store &store, const std::vector<std::string> &args);

void historyReset();
void recordAdd(const std::string &qid);
void recordUpdate(const std::string &qid, const Snapshot &snap);
void recordDelete(const std::string &qid);
int historyDepth();
int undoApply(Store &store, long long count);
void cmdUndo(Store &store, const std::vector<std::string> &args);

void cmdAdd(Store &store, const std::vector<std::string> &args);
void cmdUpdate(Store &store, const std::vector<std::string> &args);
void cmdDelete(Store &store, const std::vector<std::string> &args);

QueryFilters parseFilters(const std::vector<std::string> &args);
std::vector<RankEntry> collectEntries(Store &store, const QueryFilters &filters);
void cmdQuery(Store &store, const std::vector<std::string> &args);

StatsReport summarize(Store &store);
void cmdStats(Store &store, const std::vector<std::string> &args);

bool handleLine(Store &store, const std::string &line);
int runApp();

#endif
