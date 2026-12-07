#include "app.hpp"

std::string add_task(Store &st, const std::string &tid, const std::string &title,
                     long long priority, long long duration, long long deadline) {
    if (find_task(st, tid) != nullptr) {
        return "DUP";
    }
    Task task;
    task.tid = tid;
    task.title = title;
    task.priority = priority;
    task.duration = duration;
    task.deadline = deadline;
    task.start = -1;
    st.tasks[tid] = task;
    UndoEntry entry;
    entry.op = "ADD";
    entry.tid = tid;
    record(st, entry);
    return "";
}

std::string delete_task(Store &st, const std::string &tid) {
    Task *task = find_task(st, tid);
    if (task == nullptr) {
        return "NOENT";
    }
    UndoEntry entry;
    entry.op = "DEL";
    entry.tid = task->tid;
    entry.title = task->title;
    entry.priority = task->priority;
    entry.duration = task->duration;
    entry.deadline = task->deadline;
    entry.start = task->start;
    record(st, entry);
    st.tasks.erase(tid);
    return "";
}

std::string place_task(Store &st, const std::string &tid, long long start, const std::string &op) {
    Task *task = find_task(st, tid);
    if (task == nullptr) {
        return "NOENT";
    }
    if (start < st.open_min || start + task->duration > st.close_min) {
        return "HOURS";
    }
    if (!slot_free(st, start, start + task->duration, tid)) {
        return "OVERLAP";
    }
    if (task->start == start) {
        return "STATE";
    }
    long long previous = task->start;
    task->start = start;
    UndoEntry entry;
    entry.op = op;
    entry.tid = tid;
    entry.start = previous;
    record(st, entry);
    return "";
}

std::string set_hours(Store &st, long long open_min, long long close_min) {
    if (open_min < 0 || open_min >= close_min || close_min > 1440) {
        return "ARG";
    }
    if (breaks_outside(st, open_min, close_min)) {
        return "STATE";
    }
    if (placements_outside(st, open_min, close_min)) {
        return "STATE";
    }
    long long old_open = st.open_min;
    long long old_close = st.close_min;
    st.open_min = open_min;
    st.close_min = close_min;
    UndoEntry entry;
    entry.op = "HOURS";
    entry.open_min = old_open;
    entry.close_min = old_close;
    record(st, entry);
    return "";
}

std::string add_break(Store &st, long long start, long long end) {
    if (start < st.open_min || end > st.close_min || start >= end) {
        return "HOURS";
    }
    if (break_overlap(st, start, end)) {
        return "OVERLAP";
    }
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        const Task &task = it->second;
        if (task.start < 0) {
            continue;
        }
        if (start < task.start + task.duration && task.start < end) {
            return "OVERLAP";
        }
    }
    BreakSlot slot;
    slot.start = start;
    slot.end = end;
    st.breaks.push_back(slot);
    UndoEntry entry;
    entry.op = "BREAK";
    entry.index = st.breaks.size() - 1;
    record(st, entry);
    return "";
}

long long overrun_minutes(const Task &task) {
    long long end = task.start + task.duration;
    if (end > task.deadline) {
        return end - task.deadline;
    }
    return 0;
}
