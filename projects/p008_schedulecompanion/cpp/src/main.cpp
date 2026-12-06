#include <iostream>
#include <algorithm>
#include <vector>
#include "core.hpp"
#include "algo.hpp"
using namespace std;
using ll = long long;

void emit(Engine &ctx, const string &text) {
    ctx.pending.push_back(text);
}

void push_undo(Engine &e, const string &op) {
    e.history.push_back(op);
    if ((int)e.history.size() > 100) {
        e.history.pop_front();
        e.snaps.pop_front();
    }
    e.snaps.push_back(e.tasks);
}

void do_add(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (args.size() != 4) {
        emit(ctx, "ERR ARGS");
        return;
    }
    int id = 0;
    if (!parse_int(args[0], id) || id <= 0) {
        emit(ctx, "ERR BAD_ID");
        return;
    }
    if (find_task(e.tasks, id) >= 0) {
        emit(ctx, "ERR DUP_ID");
        return;
    }
    int p = 0;
    int d = 0;
    if (!parse_int(args[2], p) || !parse_int(args[3], d)) {
        emit(ctx, "ERR BAD_INT");
        return;
    }
    if (!valid_range(p, 0, 10) || !valid_range(d, 1, 480)) {
        emit(ctx, "ERR RANGE");
        return;
    }
    push_undo(e, "ADD");
    Task t;
    t.id = id;
    t.title = args[1];
    t.priority = p;
    t.duration = d;
    t.slot = 0;
    t.progress = 0;
    e.tasks.push_back(t);
    char buf[128];
    snprintf(buf, sizeof(buf), "OK ADD %d %d %d", id, p, d);
    emit(ctx, string(buf));
}

void write_slot(Task &task, int slot) {
    task.slot = slot;
}

int free_slot(const Engine &e, int id, int start, int duration) {
    for (size_t i = 0; i < e.tasks.size(); i++) {
        const Task &other = e.tasks[i];
        if (other.id == id || other.slot <= 0) {
            continue;
        }
        if (start < task_end(other) && other.slot < start + duration) {
            return start + 1;
        }
    }
    return start;
}

void do_alloc(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (!args.empty()) {
        emit(ctx, "ERR ARGS");
        return;
    }
    vector<pair<int, int>> intervals = collect_intervals(e.tasks);
    push_undo(e, "ALLOC");
    vector<Task *> ordered = by_id(e);
    vector<Task *> pending;
    for (size_t i = 0; i < ordered.size(); i++) {
        if (ordered[i]->slot == 0) {
            pending.push_back(ordered[i]);
        }
    }
    vector<Task *> assigned;
    int cursor = greedy_allocate(pending, intervals, assigned);
    sort(assigned.begin(), assigned.end(), [](const Task *a, const Task *b) {
        return a->id < b->id;
    });
    for (size_t i = 0; i < assigned.size(); i++) {
        const Task &t = *assigned[i];
        emit(ctx, "ALLOC " + to_string(t.id) + " " + to_string(t.slot) + " " + to_string(task_end(t)));
    }
    emit(ctx, "ALLOC_DONE " + to_string(assigned.size()) + " " + to_string(cursor));
}

void do_set(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (args.size() != 3) {
        emit(ctx, "ERR ARGS");
        return;
    }
    int id = 0;
    if (!parse_int(args[0], id) || id <= 0) {
        emit(ctx, "ERR BAD_ID");
        return;
    }
    vector<string> fields = {"title", "priority", "duration", "slot", "progress"};
    bool known = find(fields.begin(), fields.end(), args[1]) != fields.end();
    if (!known) {
        emit(ctx, "ERR FIELD");
        return;
    }
    int idx = find_task(e.tasks, id);
    if (idx < 0) {
        emit(ctx, "ERR NO_ID");
        return;
    }
    Task &task = e.tasks[idx];
    if (args[1] == "title") {
        push_undo(e, "SET");
        task.title = args[2];
        emit(ctx, "OK SET " + to_string(id) + " title " + args[2]);
        return;
    }
    int num = 0;
    if (!parse_int(args[2], num)) {
        emit(ctx, "ERR BAD_INT");
        return;
    }
    int lo = 0;
    int hi = 10;
    if (args[1] == "duration") {
        lo = 1;
        hi = 480;
    } else if (args[1] == "slot") {
        lo = 0;
        hi = 1440;
    } else if (args[1] == "progress") {
        lo = 0;
        hi = 100;
    }
    if (!valid_range(num, lo, hi)) {
        emit(ctx, "ERR RANGE");
        return;
    }
    if (args[1] == "slot") {
        if (num > 0) {
            num = free_slot(e, id, num, task.duration);
        }
        push_undo(e, "SET");
        write_slot(task, num);
    } else if (args[1] == "priority") {
        push_undo(e, "SET");
        task.priority = num;
    } else if (args[1] == "duration") {
        push_undo(e, "SET");
        task.duration = num;
    } else if (args[1] == "progress") {
        push_undo(e, "SET");
        task.progress = num;
    }
    emit(ctx, "OK SET " + to_string(id) + " " + args[1] + " " + to_string(num));
}

void do_del(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (args.size() != 1) {
        emit(ctx, "ERR ARGS");
        return;
    }
    int id = 0;
    if (!parse_int(args[0], id) || id <= 0) {
        emit(ctx, "ERR BAD_ID");
        return;
    }
    int idx = find_task(e.tasks, id);
    if (idx < 0) {
        emit(ctx, "ERR NO_ID");
        return;
    }
    push_undo(e, "DEL");
    e.tasks.erase(e.tasks.begin() + idx);
    emit(ctx, "OK DEL " + to_string(id));
}

string status_of(const Task &t) {
    string name;
    task_status_name(t, name);
    return name;
}

void do_progress(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (args.size() != 2) {
        emit(ctx, "ERR ARGS");
        return;
    }
    int id = 0;
    int delta = 0;
    if (!parse_int(args[0], id) || !parse_int(args[1], delta)) {
        emit(ctx, "ERR BAD_INT");
        return;
    }
    if (id <= 0) {
        emit(ctx, "ERR BAD_ID");
        return;
    }
    int idx = find_task(e.tasks, id);
    if (idx < 0) {
        emit(ctx, "ERR NO_ID");
        return;
    }
    push_undo(e, "PROGRESS");
    Task &task = e.tasks[idx];
    int value = task.progress + delta;
    if (value > 100) {
        value = 100;
    } else if (value < 0) {
        value = 0;
    }
    task.progress = value;
    string name;
    task_status_name(task, name);
    emit(ctx, "PROGRESS " + to_string(id) + " " + to_string(value) + " " + name);
}

void do_recommend(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (args.size() != 1) {
        emit(ctx, "ERR ARGS");
        return;
    }
    int k = 0;
    if (!parse_int(args[0], k) || k < 0) {
        emit(ctx, "ERR BAD_INT");
        return;
    }
    vector<Task *> ordered = by_id(e);
    sort(ordered.begin(), ordered.end(), [](const Task *a, const Task *b) {
        return less_recommend(*a, *b);
    });
    int limit = k < (int)ordered.size() ? k : (int)ordered.size();
    emit(ctx, "RECOMMEND " + to_string(limit));
    for (int rank = 0; rank < limit; rank++) {
        const Task &t = *ordered[rank];
        emit(ctx, "REC " + to_string(rank + 1) + " " + to_string(t.id) + " " + to_string(recommend_score(t)) + " " + t.title);
    }
}

void do_query(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (args.size() != 3) {
        emit(ctx, "ERR ARGS");
        return;
    }
    int lo = 0;
    int hi = 0;
    if (!parse_int(args[1], lo) || !parse_int(args[2], hi)) {
        emit(ctx, "ERR BAD_INT");
        return;
    }
    vector<string> statuses = {"plan", "active", "progressing", "done"};
    if (find(statuses.begin(), statuses.end(), args[0]) == statuses.end()) {
        emit(ctx, "ERR STATUS");
        return;
    }
    vector<Task *> matches;
    for (size_t i = 0; i < e.tasks.size(); i++) {
        Task &t = e.tasks[i];
        if (status_of(t) == args[0] && in_window(t.progress, lo, hi)) {
            matches.push_back(&t);
        }
    }
    sort(matches.begin(), matches.end(), [](const Task *a, const Task *b) {
        return less_query(*a, *b);
    });
    emit(ctx, "QUERY " + to_string(matches.size()));
    for (size_t i = 0; i < matches.size(); i++) {
        const Task &t = *matches[i];
        emit(ctx, "Q " + to_string(t.id) + " " + to_string(t.priority) + " " + to_string(t.progress) + " " + t.title);
    }
}

void do_stats(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (!args.empty()) {
        emit(ctx, "ERR ARGS");
        return;
    }
    vector<Task *> tasks = by_id(e);
    int total_p = 0;
    int total_g = 0;
    int total_d = 0;
    int allocated = 0;
    int counts[4] = {0, 0, 0, 0};
    for (size_t i = 0; i < tasks.size(); i++) {
        const Task &t = *tasks[i];
        total_p += t.priority;
        total_g += t.progress;
        total_d += t.duration;
        string name = status_of(t);
        if (name == "plan") {
            counts[0] += 1;
        } else if (name == "active") {
            counts[1] += 1;
        } else if (name == "progressing") {
            counts[2] += 1;
        } else {
            counts[3] += 1;
        }
        if (t.slot > 0) {
            allocated += 1;
        }
    }
    int n = (int)tasks.size();
    emit(ctx, "STATS " + to_string(n) + " " + fmt2(average((double)total_p, n)) + " " +
         fmt2(average((double)total_g, n)) + " " + to_string(total_d) + " " + to_string(allocated));
    emit(ctx, "S plan=" + to_string(counts[0]) + " active=" + to_string(counts[1]) + " progressing=" +
         to_string(counts[2]) + " done=" + to_string(counts[3]));
}

void do_report(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (!args.empty()) {
        emit(ctx, "ERR ARGS");
        return;
    }
    int counts[12];
    for (int i = 0; i < 12; i++) {
        counts[i] = 0;
    }
    for (size_t i = 0; i < e.tasks.size(); i++) {
        if (e.tasks[i].slot <= 0) {
            continue;
        }
        counts[load_index(e.tasks[i].slot)] += 1;
    }
    emit(ctx, "REPORT 12");
    for (int i = 0; i < 12; i++) {
        emit(ctx, "LOAD " + to_string(i * 120) + " " + to_string(counts[i]));
    }
    int best = 0;
    int idx = -1;
    for (int i = 0; i < 12; i++) {
        if (counts[i] > best) {
            best = counts[i];
            idx = i;
        }
    }
    int minute = idx >= 0 ? idx * 120 : 0;
    emit(ctx, "BUSIEST " + to_string(minute) + " " + to_string(best));
}

void do_undo(Engine &ctx, const vector<string> &args) {
    Engine &e = ctx;
    if (!args.empty()) {
        emit(ctx, "ERR ARGS");
        return;
    }
    if (e.history.empty()) {
        emit(ctx, "ERR EMPTY");
        return;
    }
    string op = e.history.back();
    e.history.pop_back();
    vector<Task> snap;
    if (take_snapshot(e, snap)) {
        e.tasks = snap;
    }
    emit(ctx, "UNDO " + op);
}

void dispatch(Engine &ctx, const string &cmd, const vector<string> &args) {
    if (cmd == "ADD") {
        do_add(ctx, args);
    } else if (cmd == "SET") {
        do_set(ctx, args);
    } else if (cmd == "DEL") {
        do_del(ctx, args);
    } else if (cmd == "ALLOC") {
        do_alloc(ctx, args);
    } else if (cmd == "PROGRESS") {
        do_progress(ctx, args);
    } else if (cmd == "RECOMMEND") {
        do_recommend(ctx, args);
    } else if (cmd == "QUERY") {
        do_query(ctx, args);
    } else if (cmd == "STATS") {
        do_stats(ctx, args);
    } else if (cmd == "REPORT") {
        do_report(ctx, args);
    } else if (cmd == "UNDO") {
        do_undo(ctx, args);
    } else {
        emit(ctx, "ERR UNKNOWN");
    }
}

int main(void) {
    ios::sync_with_stdio(false);
    string line;
    Engine state;
    while (getline(cin, line)) {
        vector<string> tokens = trim_split(line);
        if (tokens.empty()) {
            continue;
        }
        if (tokens[0] == "QUIT" || tokens[0] == "EOF") {
            break;
        }
        dispatch(state, tokens[0], vector<string>(tokens.begin() + 1, tokens.end()));
    }
    for (size_t i = 0; i < state.pending.size(); i++) {
        cout << state.pending[i] << "\n";
    }
    return 0;
}
