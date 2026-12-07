#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

using namespace std;

struct Task {
  string id;
  string project;
  int pri;
  int est;
  int act;
  int revs;
  string status;
  string assignee;
};

struct UndoEntry {
  string kind;
  string id;
  bool has_snap;
  Task snap;
};

extern vector<Task> g_tasks;
extern vector<string> g_projects;
extern vector<UndoEntry> g_hist;

vector<string> split_line(const string &line);
bool valid_name(const string &tok, size_t maxlen);
bool valid_id(const string &tok);
bool valid_project(const string &tok);
bool valid_assignee(const string &tok);
bool valid_status(const string &tok);
bool parse_int_strict(const string &tok, long long &out);
bool parse_range(const string &tok, int lo, int hi, int &out);
int status_index(const string &tok);

void reset_store();
int find_index(const string &tid);
Task *find_task(const string &tid);
bool project_exists(const string &name);
void touch_project(const string &name);
bool insert_task(const Task &rec);
bool restore_task(const Task &rec);
bool replace_at(int idx, const Task &rec);
bool remove_at(int idx);
bool remove_by_id(const string &tid);
int total_tasks();
int project_total(const string &name);

void reset_history();
int history_depth();
string peek_kind();
void record_action(const string &kind, const Task *snap, const string &tid);
bool undo_actions(int n, int &applied, int &remaining);

string cmd_add(const vector<string> &toks);
string cmd_set(const vector<string> &toks);
string cmd_assign(const vector<string> &toks);
string cmd_log(const vector<string> &toks);
string cmd_del(const vector<string> &toks);
string cmd_undo(const vector<string> &toks);

bool matches(const Task &task, const string &project, const string &status_filter, bool has_status, int minpri, bool has_minpri);
vector<Task *> select_tasks(const string &project, const string &status_filter, bool has_status, int minpri, bool has_minpri);
string format_row(const Task &task);
string cmd_list(const vector<string> &toks);

bool rank_less(const Task *a, const Task *b);
int score_of(const Task &task);
string cmd_rank(const vector<string> &toks);

struct Stats {
  long long n;
  long long done;
  long long open;
  long long est;
  long long act;
  long long avgpri;
  long long medest;
  long long over;
  long long effbp;
};

long long median_estimate(vector<Task *> rows);
Stats summarize(const string &project);
string format_stats(const string &project, const Stats &s);
string cmd_stats(const vector<string> &toks);

string dispatch(const vector<string> &toks);
void run_engine();
