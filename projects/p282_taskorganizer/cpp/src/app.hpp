#ifndef APP_HPP
#define APP_HPP

#include <stddef.h>
#include <string>
#include <vector>

struct Task {
    std::string id;
    int prio;
    int dur;
    int start;
    int deadline;
    int progress;
    std::string tag;
};

struct Store {
    std::vector<Task> tasks;
};

struct Record {
    std::string id;
    bool existed;
    Task old;
};

struct Journal {
    std::vector<Record> records;
};

struct PlanEntry {
    std::string id;
    int effStart;
    int effEnd;
    int slack;
};

std::vector<std::string> splitLine(const std::string &line);
bool isAsciiAlnum(char ch);
bool isValidId(const std::string &tok);
bool isValidTag(const std::string &tok);
bool parseInteger(const std::string &tok, int &out);
bool parseIntIn(const std::string &tok, int low, int high, int &out);

std::string statusOf(const Task &task);
Task *findTask(Store &store, const std::string &id);
const Task *findTask(const Store &store, const std::string &id);
bool insertTask(Store &store, const Task &task);
bool removeTask(Store &store, const std::string &id);
bool replaceTask(Store &store, const std::string &id, const Task &task);
std::vector<Task> sortedTasks(const Store &store);

bool validateSlot(int prio, int dur, int start, int deadline);

std::string handleAdd(Store &store, Journal &journal, const std::vector<std::string> &args);
std::string handleUpdate(Store &store, Journal &journal, const std::vector<std::string> &args);
std::string handleProgress(Store &store, Journal &journal, const std::vector<std::string> &args);
std::string handleDelete(Store &store, Journal &journal, const std::vector<std::string> &args);

void pushRecord(Journal &journal, const std::string &id, bool existed, const Task *old);
std::string undoLast(Store &store, Journal &journal);

std::string taskRow(const Task &task);
bool selectTasks(const Store &store, const std::vector<std::string> &args, std::vector<Task> &out, std::string &err);

int scoreOf(const Task &task);
std::vector<Task> rankTasks(const Store &store, int limit);
std::vector<PlanEntry> planSlots(const Store &store);

int medianValue(std::vector<int> values);
std::string bestTaskId(const Store &store);
std::vector<std::string> statsLines(const Store &store);

std::vector<std::string> dispatch(Store &store, Journal &journal, const std::vector<std::string> &tokens);

#endif
