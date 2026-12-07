#ifndef APP_HPP
#define APP_HPP

#include <map>
#include <string>
#include <vector>

struct Task {
    std::string task_id;
    std::string title;
    int priority;
    int duration;
    int deadline;
    int progress;

    Task();
    Task(const std::string &id, const std::string &name, int prio,
         int length, int due, int done);
    Task clone() const;
    std::string status() const;
};

class Store {
public:
    std::map<std::string, Task> tasks;

    Task *get(const std::string &task_id);
    bool exists(const std::string &task_id) const;
    void insert(const Task &task);
    bool remove(const std::string &task_id);
    std::vector<Task *> ordered();
    int count() const;
};

class History {
public:
    struct Entry {
        std::string action;
        std::string task_id;
        Task before;
        bool has_before;
        Entry();
    };

    std::vector<Entry> entries;
    void record(const std::string &action, const Task *before,
                const std::string &task_id);
    bool empty() const;
    std::string undo(Store &store, const std::vector<std::string> &parts);
};

std::vector<std::string> tokenize(const std::string &line);
int parseInteger(const std::string &text);
bool validId(const std::string &value);
bool validTitle(const std::string &value);

std::string addTask(Store &store, History &history,
                    const std::vector<std::string> &parts);
std::string updateTask(Store &store, History &history,
                       const std::vector<std::string> &parts);
std::string deleteTask(Store &store, History &history,
                       const std::vector<std::string> &parts);
std::string setProgress(Store &store, History &history,
                        const std::vector<std::string> &parts);

std::string listTasks(Store &store, const std::vector<std::string> &parts);

std::vector<Task *> rankedTasks(Store &store);
std::string rankCommand(Store &store, const std::vector<std::string> &parts);
std::string scheduleCommand(Store &store,
                            const std::vector<std::string> &parts);

std::string statsCommand(Store &store, const std::vector<std::string> &parts);
std::string dispatch(Store &store, History &history,
                     const std::vector<std::string> &parts);

#endif
