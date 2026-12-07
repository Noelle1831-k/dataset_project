#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <map>
#include <string>
#include <vector>

struct Task {
    std::string id;
    std::string title;
    std::string assignee;
    int priority;
    int deadline;
    int estimate;
    int logged;
    std::string status;
};

struct Member {
    std::string id;
    std::string name;
    int capacity;
};

struct UndoEntry {
    std::string kind;
    std::string id;
    Task prev;
};

struct Store {
    std::map<std::string, Task> tasks;
    std::map<std::string, Member> members;
    std::vector<UndoEntry> history;
    int now;
    int seq;
};

std::vector<std::string> tokenize(const std::string &line);
bool parse_int(const std::string &text, int &out);
bool in_range(int value, int low, int high);
std::string to_upper(const std::string &text);
std::string parse_status(const std::string &text);
bool valid_id(const std::string &text);
std::string join_title(const std::vector<std::string> &tokens, std::size_t start);
bool split_command(const std::string &line, std::string &cmd, std::vector<std::string> &args);

Store new_store();
Task copy_task(const Task &task);
Task *find_task(Store &store, const std::string &tid);
Member *find_member(Store &store, const std::string &mid);
int progress_of(const Task &task);
int bump_seq(Store &store);

void record_add(Store &store, const std::string &kind, const std::string &id);
void record_prev(Store &store, const std::string &kind, const std::string &id, const Task &prev);
std::string undo(Store &store);

std::string cmd_member(Store &store, const std::vector<std::string> &args);
std::string cmd_task(Store &store, const std::vector<std::string> &args);
std::string cmd_assign(Store &store, const std::vector<std::string> &args);
std::string cmd_log(Store &store, const std::vector<std::string> &args);
std::string cmd_status(Store &store, const std::vector<std::string> &args);
std::string cmd_del(Store &store, const std::vector<std::string> &args);

std::string cmd_list(Store &store, const std::vector<std::string> &args);
std::string cmd_rank(Store &store, const std::vector<std::string> &args);
std::string cmd_stats(Store &store, const std::vector<std::string> &args);

#endif
