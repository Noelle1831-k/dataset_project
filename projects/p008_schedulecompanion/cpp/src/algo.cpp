#include "algo.hpp"
#include <algorithm>

int recommend_score(const Task &t) {
    int bonus = t.duration <= 60 ? 50 : 0;
    return t.priority * 1000 + (100 - t.progress) * 5 + bonus;
}

bool task_status_name(const Task &t, string &out) {
    if (t.progress >= 100) {
        out = "done";
        return true;
    } else if (t.progress >= 70) {
        out = "progressing";
        return true;
    } else if (t.progress >= 30) {
        out = "active";
        return true;
    }
    out = "plan";
    return false;
}

double average(double total, int count) {
    if (count == 0) {
        return 0.0;
    }
    return total / (double)count;
}

int task_end(const Task &t) {
    if (t.slot <= 0) {
        return 0;
    }
    return t.slot + t.duration;
}

int alloc_weight(const Task &t) {
    int weight = 100 - t.progress;
    return -(t.priority * 100 + weight);
}

bool less_alloc(const Task &a, const Task &b) {
    int wa = alloc_weight(a);
    int wb = alloc_weight(b);
    if (wa != wb) {
        return wa < wb;
    }
    if (a.duration != b.duration) {
        return a.duration < b.duration;
    }
    return a.id < b.id;
}

bool less_recommend(const Task &a, const Task &b) {
    int sa = recommend_score(a);
    int sb = recommend_score(b);
    if (sa != sb) {
        return sa > sb;
    }
    if (a.duration != b.duration) {
        return a.duration < b.duration;
    }
    return a.id < b.id;
}

bool less_query(const Task &a, const Task &b) {
    if (a.priority != b.priority) {
        return a.priority > b.priority;
    }
    if (a.progress != b.progress) {
        return a.progress > b.progress;
    }
    return a.id < b.id;
}

bool overlaps(int start, int duration, const vector<pair<int, int>> &intervals) {
    int end = start + duration;
    for (size_t i = 0; i < intervals.size(); i++) {
        int a = intervals[i].first;
        int b = intervals[i].second;
        if (start < b && a < end) {
            return true;
        }
    }
    return false;
}

int load_index(int slot) {
    int idx = slot / 120;
    if (idx >= 12) {
        idx = 11;
    }
    return idx;
}

bool in_window(int progress, int lo, int hi) {
    return progress >= lo && progress <= hi;
}


int greedy_allocate(vector<Task *> &pending, vector<pair<int, int>> &intervals, vector<Task *> &assigned) {
    vector<Task *> queue = pending;
    sort(queue.begin(), queue.end(), [](const Task *a, const Task *b) {
        return less_alloc(*a, *b);
    });
    int cursor = 0;
    int rounds = 0;
    int limit = (int)queue.size();
    while (!queue.empty() && rounds <= limit) {
        rounds += 1;
        vector<Task *> retry;
        for (size_t i = 0; i < queue.size(); i++) {
            Task *t = queue[i];
            int start = cursor;
            if (!overlaps(start, t->duration, intervals)) {
                t->slot = start > 0 ? start : 1;
                intervals.push_back(make_pair(t->slot, t->slot + t->duration));
                cursor = t->slot + t->duration;
                assigned.push_back(t);
                continue;
            }
            // conflicting task goes back into the next queue round
            int nxt = -1;
            for (size_t k = 0; k < intervals.size(); k++) {
                if (intervals[k].second >= start) {
                    nxt = intervals[k].second;
                    break;
                }
            }
            cursor = nxt > cursor ? nxt : cursor + 1;
            retry.push_back(t);
        }
        queue = retry;
    }
    return cursor;
}

vector<int> sorted_ids(const vector<Task> &tasks) {
    vector<int> ids;
    for (size_t i = 0; i < tasks.size(); i++) {
        ids.push_back(tasks[i].id);
    }
    sort(ids.begin(), ids.end());
    return ids;
}

int find_task(const vector<Task> &tasks, int id) {
    for (size_t i = 0; i < tasks.size(); i++) {
        if (tasks[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}
