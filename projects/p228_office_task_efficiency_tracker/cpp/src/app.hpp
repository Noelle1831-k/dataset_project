#ifndef APP_HPP
#define APP_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <map>
#include <stdexcept>

const int SCORE_SCALE = 1000;
const int LATE_PENALTY = 50;
const int MAX_RANK = 512;
const int MAX_TASKS = 512;
const int MAX_HISTORY = 128;
const int MAX_INT_VALUE = 1000000000;
const int MAX_BUDGET = 100000000;
const int NO_DAY = -1;

extern const char *STATUS_OPEN;
extern const char *STATUS_ACTIVE;
extern const char *STATUS_DONE;

struct Task {
    std::string tid;
    std::string name;
    std::string category;
    int deadline;
    int estimate;
    int spent;
    std::string status;
    int doneDay;
};

struct Store {
    std::vector<Task> tasks;
    std::map<std::string, int> index;

    int size() const;
    bool has(const std::string &tid) const;
    Task *find(const std::string &tid);
    bool insert(const Task &task);
    bool remove(const std::string &tid);
    void reindexFrom(std::size_t start);
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task> &frame);
    std::map<std::string, int> statusCounts() const;
};

struct Outcome {
    bool ok;
    std::string code;
    std::vector<std::string> lines;
};

struct History {
    std::vector<std::vector<Task> > frames;

    int depth() const;
    void record(const Store &storeObj);
    void discard();
    int undo(Store &storeObj);
    void reset();
};

inline Outcome okResult(const std::vector<std::string> &lines)
{
    Outcome out;
    out.ok = true;
    out.code = "";
    out.lines = lines;
    return out;
}

inline Outcome errResult(const std::string &code)
{
    Outcome out;
    out.ok = false;
    out.code = code;
    out.lines.clear();
    return out;
}

Task makeTask(const std::string &tid, const std::string &name,
              const std::string &category, int deadline, int estimate);
bool taskOverdue(const Task &task);
bool taskFinished(const Task &task);

std::vector<std::string> tokenize(const std::string &line);
bool isWord(const std::string &token);
bool parseInteger(const std::string &token, long long &out);
bool parseNonNegative(const std::string &token, int &out);
bool parsePositive(const std::string &token, int &out);
bool parseFilter(const std::string &token, std::string &out);

Outcome applyMutation(Store &storeObj, const std::string &verb,
                      const std::vector<std::string> &args);

int scoreOf(const Task &task);
bool compareRank(const Task &left, const Task &right);
std::vector<Task> rankTasks(const std::vector<Task> &tasks, int limit);
Outcome runRank(Store &storeObj, const std::vector<std::string> &args);

bool matchesFilter(const Task &task, const std::string &category,
                   const std::string &status, bool wildCategory,
                   bool wildStatus);
std::vector<Task> selectTasks(const Store &storeObj, const std::string &category,
                              bool wildCategory, const std::string &status,
                              bool wildStatus);
bool compareListing(const Task &left, const Task &right);
std::vector<Task> sortListing(const std::vector<Task> &tasks);
std::string formatTask(const Task &task);
Outcome runList(Store &storeObj, const std::vector<std::string> &args);

int meanScore(const std::vector<int> &scores);
int medianScore(const std::vector<int> &scores);
void extremes(const std::vector<int> &scores, int &high, int &low);
std::vector<Task> dueCandidates(const Store &storeObj, int day);
bool comparePlan(const Task &left, const Task &right);
Outcome runStats(Store &storeObj, const std::vector<std::string> &args);
Outcome runPlan(Store &storeObj, const std::vector<std::string> &args);

std::vector<std::string> dispatch(Store &storeObj, History &hist,
                                  const std::string &verb,
                                  const std::vector<std::string> &args);
std::vector<std::string> execute(Store &storeObj, History &hist,
                                 const std::string &line);

#endif
