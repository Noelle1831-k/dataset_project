// Range scans, case-insensitive title search and row formatting.

#include "app.hpp"

using namespace std;

namespace ts {

bool parse_window(const vector<string> &parts, int *lo, int *hi, string *err) {
    int left = 0;
    int right = 0;
    bool ok = false;
    if ((int)parts.size() >= 2) {
        ok = parse_int(parts[0], &left) && parse_int(parts[1], &right);
    }
    if (!ok) {
        *err = "ERR ARGS";
        return false;
    }
    if (left < 0 || right > DAY_MIN || left > right) {
        *err = "ERR RANGE";
        return false;
    }
    *lo = left;
    *hi = right;
    return true;
}

vector<Task> list_order(vector<Task> rows) {
    sort(rows.begin(), rows.end(), [](const Task &a, const Task &b) {
        if (a.start != b.start) {
            return a.start < b.start;
        }
        if (a.prio != b.prio) {
            return a.prio > b.prio;
        }
        return a.tid < b.tid;
    });
    return rows;
}

vector<Task> range_scan(Store &st, int lo, int hi) {
    vector<Task> rows;
    for (int i = 0; i < (int)st.tasks.size(); i += 1) {
        if (st.tasks[i].start >= lo && st.tasks[i].start <= hi) {
            rows.push_back(st.tasks[i]);
        }
    }
    return list_order(rows);
}

vector<Task> keyword_scan(Store &st, const string &needle) {
    vector<Task> rows;
    string want = to_lower(needle);
    for (int i = 0; i < (int)st.tasks.size(); i += 1) {
        string hay = to_lower(st.tasks[i].title);
        if (hay.find(want) != string::npos) {
            rows.push_back(st.tasks[i]);
        }
    }
    return list_order(rows);
}

string format_task(const Task &task) {
    return to_string(task.tid) + " " + to_string(task.prio) + " " + to_string(task.start) + " " +
           to_string(task.end()) + " " + task.title;
}

}
