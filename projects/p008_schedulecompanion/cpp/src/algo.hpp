#ifndef ALGO_HPP
#define ALGO_HPP

#include <vector>
#include <string>
#include <utility>
using namespace std;

struct Task {
    int id;
    string title;
    int priority;
    int duration;
    int slot;
    int progress;
};

int task_end(const Task &t);
int recommend_score(const Task &t);
int load_index(int slot);
int greedy_allocate(vector<Task *> &pending, vector<pair<int, int>> &intervals, vector<Task *> &assigned);
bool less_alloc(const Task &a, const Task &b);
bool less_recommend(const Task &a, const Task &b);
bool less_query(const Task &a, const Task &b);
bool in_window(int progress, int lo, int hi);
vector<int> sorted_ids(const vector<Task> &tasks);
int alloc_weight(const Task &t);
int find_task(const vector<Task> &tasks, int id);
bool task_status_name(const Task &t, string &out);
double average(double total, int count);

#endif
