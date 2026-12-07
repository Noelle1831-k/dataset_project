#ifndef SCHEDULESYNC_APP_HPP
#define SCHEDULESYNC_APP_HPP

#include <cstddef>
#include <map>
#include <string>
#include <vector>

struct Task {
    long long ident;
    std::string title;
    int priority;
    int start;
    int duration;
    std::string tag;

    Task();
    Task(long long id, const std::string &name, int prio, int begin,
         int length, const std::string &label);
    int finish() const;
    Task clone() const;
};

struct Store {
    std::map<long long, Task> items;

    bool has(long long ident) const;
    Task *get(long long ident);
    void insert(const Task &task);
    bool remove(long long ident);
    void replace(const Task &task);
    std::size_t count() const;
    std::vector<Task> allTasks() const;
};

struct HistoryEntry {
    std::string action;
    long long ident;
    bool hasBefore;
    Task before;
};

struct History {
    std::vector<HistoryEntry> entries;
    std::size_t limit;

    explicit History(std::size_t cap = 256);
    void record(const std::string &action, long long ident, const Task *before);
    bool undo(Store &store, std::string &action, long long &ident);
};

struct AddValues {
    long long ident;
    std::string title;
    int priority;
    int start;
    int duration;
    std::string tag;
};

struct UpdateValues {
    long long ident;
    int priority;
    int start;
    int duration;
};

bool tokenizeLine(const std::string &line, std::vector<std::string> &tokens);
bool parseLong(const std::string &text, long long low, long long high,
               long long &value);
bool validWord(const std::string &text, std::size_t limit = 32);
bool parseAdd(const std::vector<std::string> &args, AddValues &out);
bool parseUpdate(const std::vector<std::string> &args, UpdateValues &out);
bool parseWindow(const std::vector<std::string> &args,
                 long long &begin, long long &end);

std::string addTask(Store &store, History &history, const AddValues &values);
std::string updateTask(Store &store, History &history,
                       const UpdateValues &values);
std::string deleteTask(Store &store, History &history, long long ident);
std::string rollback(Store &store, History &history);

std::vector<Task> selectTasks(Store &store, long long begin, long long end,
                              int minPriority, bool hasMinimum);
std::vector<std::string> queryTasks(Store &store, long long begin,
                                    long long end, int minPriority,
                                    bool hasMinimum);
std::vector<std::string> rankTasks(Store &store, long long limit);
std::string buildReport(Store &store, long long begin, long long end);

#endif
