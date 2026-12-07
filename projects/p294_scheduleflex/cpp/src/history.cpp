#include "app.hpp"

void record(Store &st, const UndoEntry &entry) {
    st.reverse_cmds.push_back(entry);
}

std::size_t depth(const Store &st) {
    return st.reverse_cmds.size();
}

std::string undo(Store &st) {
    if (st.reverse_cmds.empty()) {
        return "";
    }
    UndoEntry entry = st.reverse_cmds.back();
    st.reverse_cmds.pop_back();
    const std::string op = entry.op;
    if (op == "ADD") {
        st.tasks.erase(entry.tid);
    } else if (op == "DEL") {
        Task task;
        task.tid = entry.tid;
        task.title = entry.title;
        task.priority = entry.priority;
        task.duration = entry.duration;
        task.deadline = entry.deadline;
        task.start = entry.start;
        st.tasks[task.tid] = task;
    } else if (op == "SCHED" || op == "AUTO") {
        Task *task = find_task(st, entry.tid);
        if (task != nullptr) {
            task->start = entry.start;
        }
    } else if (op == "HOURS") {
        st.open_min = entry.open_min;
        st.close_min = entry.close_min;
    } else if (op == "BREAK") {
        if (entry.index < st.breaks.size()) {
            st.breaks.erase(st.breaks.begin() + static_cast<std::ptrdiff_t>(entry.index));
        }
    }
    return op;
}
