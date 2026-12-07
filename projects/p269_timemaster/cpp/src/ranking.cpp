#include "app.hpp"

using namespace std;

bool taskLess(const Task *a, const Task *b) {
    if (a->prio != b->prio) {
        return a->prio > b->prio;
    }
    if (a->rem != b->rem) {
        return a->rem < b->rem;
    }
    return a->id < b->id;
}

vector<Task *> sortTasks(const vector<Task *> &tasks) {
    vector<Task *> ordered = tasks;
    sort(ordered.begin(), ordered.end(), taskLess);
    return ordered;
}

vector<Task *> orderActive(State &st) {
    return sortTasks(activeTasks(st));
}

vector<string> rankReport(State &st, int k) {
    vector<Task *> pool = orderActive(st);
    int limit = k < (int)pool.size() ? k : (int)pool.size();
    vector<string> lines;
    char buffer[64];
    snprintf(buffer, sizeof(buffer), "OK RANK %d", limit);
    lines.push_back(string(buffer));
    int pos = 1;
    while (pos <= limit) {
        Task *task = pool[pos - 1];
        snprintf(buffer, sizeof(buffer), "R %d %s %d %d", pos, task->id.c_str(),
                 task->prio, task->rem);
        lines.push_back(string(buffer));
        pos++;
    }
    return lines;
}
