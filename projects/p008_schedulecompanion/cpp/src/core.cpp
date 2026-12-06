#include "core.hpp"
#include <algorithm>
#include <cstdio>
#include <cctype>
#include <sstream>

int all_digits(const string &token, size_t start) {
    for (size_t i = start; i < token.size(); i++) {
        if (!isdigit((unsigned char)token[i])) {
            return 0;
        }
    }
    return 1;
}

bool parse_int(const string &token, int &value) {
    if (token.size() == 0) {
        return false;
    }
    size_t i = 0;
    if (token[0] == '-' || token[0] == '+') {
        if (token.size() == 1) {
            return false;
        }
        i = 1;
    }
    if (!all_digits(token, i)) {
        return false;
    }
    int parsed = 0;
    for (size_t j = i; j < token.size(); j++) {
        parsed = parsed * 10 + (token[j] - '0');
    }
    value = (token[0] == '-') ? -parsed : parsed;
    return true;
}

double fmt_value(double value) {
    if (value < 0.0 && value > -1e-9) {
        return 0.0;
    }
    if (value > 0.0 && value < 1e-9) {
        return 0.0;
    }
    return value;
}

string fmt2(double value) {
    char buf[64];
    snprintf(buf, sizeof(buf), "%.2f", fmt_value(value));
    return string(buf);
}

vector<pair<int, int>> collect_intervals(const vector<Task> &tasks) {
    vector<pair<int, int>> intervals;
    vector<int> ids = sorted_ids(tasks);
    for (size_t i = 0; i < ids.size(); i++) {
        int idx = find_task(tasks, ids[i]);
        if (idx < 0) {
            continue;
        }
        const Task &t = tasks[idx];
        if (t.slot > 0) {
            intervals.push_back(make_pair(t.slot, task_end(t)));
        }
    }
    return intervals;
}


vector<string> split_ws(const string &line) {
    vector<string> out;
    istringstream ss(line);
    string tok;
    while (ss >> tok) {
        out.push_back(tok);
    }
    return out;
}

vector<string> trim_split(const string &raw) {
    string copy = raw;
    while (!copy.empty() && ((int)copy.back() == 13 || (int)copy.back() == 32 || (int)copy.back() == 9)) {
        copy.pop_back();
    }
    size_t start = 0;
    while (start < copy.size() && ((int)copy[start] == 32 || (int)copy[start] == 9)) {
        start++;
    }
    return split_ws(copy.substr(start));
}

bool valid_range(int value, int lo, int hi) {
    return value >= lo && value <= hi;
}

bool take_snapshot(Engine &e, vector<Task> &snap) {
    if (e.snaps.empty()) {
        return false;
    }
    snap = e.snaps.back();
    e.snaps.pop_back();
    return true;
}

vector<Task *> by_id(Engine &e) {
    vector<Task *> out;
    vector<int> ids = sorted_ids(e.tasks);
    for (size_t i = 0; i < ids.size(); i++) {
        int idx = find_task(e.tasks, ids[i]);
        if (idx >= 0) {
            out.push_back(&e.tasks[idx]);
        }
    }
    return out;
}
