#ifndef TASKMASTER_APP_HPP
#define TASKMASTER_APP_HPP

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Task {
    int tid;
    std::string name;
    int priority;
    int duration;
    int deadline;
    int status;
    int start;
    int finish;
    Task();
    Task(int id, const std::string &label, int prio, int dur, int due);
};

struct Store {
    std::vector<Task> tasks;
    std::map<int, int> by_id;
    int size() const;
    Task *find(int tid);
    bool add(const Task &task);
    bool remove(int tid);
    void rebuild();
    std::vector<Task> snapshot() const;
    void restore(const std::vector<Task> &snapshot);
};

struct History {
    std::vector<std::vector<Task> > frames;
    int size() const;
    void clear();
    void record(const std::vector<Task> &snapshot);
    bool undo(std::vector<Task> &snapshot);
    int peek_size() const;
};

struct ScheduleResult {
    std::vector<Task> slots;
    int missed;
    int cursor;
};

namespace parser {
bool parse_int(const std::string &text, int low, int high, int &out);
bool is_name(const std::string &text);
std::vector<std::string> tokenize(const std::string &line);
bool is_mode(const std::string &text);
std::string status_token(int status);
}

namespace ranking {
int pressure(const Task &task);
int compare_tasks(const Task &left, const Task &right);
void sort_tasks(std::vector<Task> &tasks);
std::vector<Task> top_tasks(std::vector<Task> tasks, int limit);
}

namespace mutations {
std::string add_task(Store &store, int tid, const std::string &name,
                     int priority, int duration, int deadline);
std::string update_task(Store &store, int tid, int priority, int duration, int deadline);
std::string done_task(Store &store, int tid, int actual);
std::string delete_task(Store &store, int tid);
void schedule_tasks(Store &store, int start, ScheduleResult &result);
}

namespace query {
bool matches(const Task &task, const std::string &mode);
std::vector<Task> filter_tasks(const std::vector<Task> &tasks, const std::string &mode);
std::vector<Task> list_tasks(const Store &store, const std::string &mode, int limit);
int count_status(const std::vector<Task> &tasks, int status);
}

namespace analytics {
int median_duration(std::vector<int> values);
int basis_points(int numerator, int denominator);
std::vector<std::string> stats_lines(const std::vector<Task> &tasks);
}

#endif
