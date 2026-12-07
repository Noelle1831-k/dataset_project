#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

const int CAP_TASKS = 512;
const int CAP_DEPS = 32;
const int CAP_HISTORY = 100;
const int MAX_ID = 999999;
const int MAX_DUR = 100000;
const int MAX_DEADLINE = 1000000;
const int MAX_TOKENS = 16;

struct Task {
    int id;
    int dur;
    int prio;
    int deadline;
    std::vector<int> deps;
};

struct Slot {
    int id;
    int start;
    int end;
};

struct Store {
    std::vector<Task> tasks;
    std::size_t count() const;
    bool has(int id) const;
    std::size_t index_of(int id) const;
    const Task *find(int id) const;
    bool insert(const Task &task);
    bool replace(const Task &task);
    bool remove(int id);
    std::vector<int> sorted_ids() const;
};

struct History {
    std::vector<Store> frames;
    void record(const Store &source);
    bool can_undo() const;
    bool undo(Store &target);
    std::size_t depth() const;
};

namespace parser {
void tok_split(const std::string &line, std::vector<std::string> &out);
bool parse_uint(const std::string &text, int &value);
bool in_range(int value, int low, int high);
bool parse_deps(const std::string &text, int self_id, std::vector<int> &out);
std::string format_deps(const std::vector<int> &deps);
}

namespace mutations {
bool check_fields(const std::vector<std::string> &raw, int self_id, Task &out);
std::string add_task(Store &store, History &history, const std::vector<std::string> &raw);
std::string update_task(Store &store, History &history, const std::vector<std::string> &raw);
std::string delete_task(Store &store, History &history, const std::vector<std::string> &raw);
}

namespace query {
std::string render_task(const Task &task);
std::vector<std::string> all_tasks(const Store &store);
std::vector<std::string> matching_tasks(const Store &store, int prio_min, int dl_max);
std::vector<std::string> handle_list(const Store &store, const std::vector<std::string> &raw);
std::vector<std::string> handle_query(const Store &store, const std::vector<std::string> &raw);
}

namespace ranking {
bool detect_cycle(const Store &store);
bool prefer(const Task &task, const Task &incumbent);
bool schedule(const Store &store, int now, std::vector<Slot> &order, int &makespan, int &late);
std::vector<std::string> handle_rank(const Store &store, const std::vector<std::string> &raw);
std::vector<std::string> handle_plan(const Store &store, const std::vector<std::string> &raw);
}

namespace analytics {
std::string render_stats(const Store &store);
std::vector<std::string> handle_stats(const Store &store, const std::vector<std::string> &raw);
}

#endif
