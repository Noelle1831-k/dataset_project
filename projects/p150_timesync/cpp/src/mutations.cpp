// State transitions for add, update and delete with invariant checks.

#include "app.hpp"

using namespace std;

namespace ts {

bool check_slot(int prio, int start, int dur, string *err) {
    if (prio < 0 || prio > 5) {
        *err = "ERR RANGE";
        return false;
    }
    if (start < 0 || start > DAY_MIN - SLOT_MIN) {
        *err = "ERR RANGE";
        return false;
    }
    if (dur < SLOT_MIN || dur > 480) {
        *err = "ERR RANGE";
        return false;
    }
    if (dur % SLOT_MIN != 0) {
        *err = "ERR RANGE";
        return false;
    }
    if (start + dur > DAY_MIN) {
        *err = "ERR RANGE";
        return false;
    }
    return true;
}

string do_add(Store &st, History &hist, const vector<string> &parts) {
    if ((int)parts.size() < 5) {
        return "ERR ARGS";
    }
    int tid = 0;
    if (!parse_uint(parts[0], &tid) || st.exists(tid)) {
        return "ERR ID";
    }
    int prio = 0;
    int start = 0;
    int dur = 0;
    if (!parse_int(parts[1], &prio) || !parse_int(parts[2], &start) || !parse_int(parts[3], &dur)) {
        return "ERR ARGS";
    }
    string err;
    if (!check_slot(prio, start, dur, &err)) {
        return err;
    }
    string title = join_title(parts, 4);
    if (!valid_title(title)) {
        return "ERR TITLE";
    }
    if (st.count() >= MAX_TASKS) {
        return "ERR LIMIT";
    }
    Task task;
    task.tid = tid;
    task.title = title;
    task.prio = prio;
    task.start = start;
    task.dur = dur;
    st.insert(task);
    hist.record_add(tid);
    return "OK ADD " + to_string(tid);
}

string do_upd(Store &st, History &hist, const vector<string> &parts) {
    if ((int)parts.size() < 4) {
        return "ERR ARGS";
    }
    int tid = 0;
    if (!parse_uint(parts[0], &tid)) {
        return "ERR ID";
    }
    Task *task = st.get(tid);
    if (task == NULL) {
        return "ERR ID";
    }
    int prio = 0;
    int start = 0;
    int dur = 0;
    if (!parse_int(parts[1], &prio) || !parse_int(parts[2], &start) || !parse_int(parts[3], &dur)) {
        return "ERR ARGS";
    }
    string err;
    if (!check_slot(prio, start, dur, &err)) {
        return err;
    }
    hist.record_update(task->clone());
    task->prio = prio;
    task->start = start;
    task->dur = dur;
    return "OK UPD " + to_string(tid);
}

string do_del(Store &st, History &hist, const vector<string> &parts) {
    if (parts.empty()) {
        return "ERR ARGS";
    }
    int tid = 0;
    if (!parse_uint(parts[0], &tid)) {
        return "ERR ID";
    }
    Task *task = st.get(tid);
    if (task == NULL) {
        return "ERR ID";
    }
    hist.record_delete(task->clone());
    st.remove(tid, NULL);
    return "OK DEL " + to_string(tid);
}

string do_undo(Store &st, History &hist, const vector<string> &parts) {
    if (!parts.empty()) {
        return "ERR ARGS";
    }
    if (!hist.can_undo()) {
        return "ERR EMPTY";
    }
    hist.undo(st);
    return "OK UNDO " + to_string(hist.undo_count);
}

}
