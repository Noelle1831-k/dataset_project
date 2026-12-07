#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

const int MAX_TASKS = 2000;
const int HISTORY_LIMIT = 500;
const int ID_HIGH = 1000000;
const int TITLE_LIMIT = 32;

struct Task {
    int id;
    string title;
    string assignee;
    int priority;
    int deadline;
    int effort;
    int progress;
};

struct Entry {
    string kind;
    int task_id;
    int old_priority;
    int old_deadline;
    int old_effort;
    int old_progress;
    string old_assignee;
    Task snapshot;
};

struct Store {
    vector<Task> tasks;
    vector<Entry> history;
    int dropped;
};

vector<string> split_line(const string &line);
bool parse_int(const string &text, int &out);
bool parse_domain(const string &text, int low, int high, int &out, string &error);
bool is_word(const string &text, int limit = TITLE_LIMIT);
string upper_word(const string &text);
string parse_status(const string &text);

Task make_task(int task_id, const string &title, const string &assignee, int priority, int deadline, int effort);
Store new_store();
string status_of(const Task &task);
int find_index(const Store &state, int task_id);
Task *find_task(Store &state, int task_id);
int insert_task(Store &state, const Task &task);
Task remove_at(Store &state, int index);
Task snapshot(const Task &task);
void restore(Store &state, const Task &task);

string apply_add(Store &state, const vector<string> &tokens);
string apply_update(Store &state, const vector<string> &tokens);
string apply_assign(Store &state, const vector<string> &tokens);
string apply_progress(Store &state, const vector<string> &tokens);
string apply_del(Store &state, const vector<string> &tokens);

void record(Store &state, const Entry &entry);
string undo(Store &state);

vector<string> list_tasks(Store &state, const vector<string> &tokens);

bool compare_tasks(const Task &left, const Task &right);
vector<Task> candidates(Store &state, const string &member_filter);
int score_of(const Task &task);
vector<string> rank_tasks(Store &state, const vector<string> &tokens);

vector<string> stats(Store &state, const vector<string> &tokens);
vector<string> sched(Store &state, const vector<string> &tokens);

vector<string> dispatch(Store &state, const vector<string> &tokens);

#endif
