#include "app.hpp"

void init_store(Store &st) {
    st.tasks.clear();
    st.breaks.clear();
    st.open_min = 540;
    st.close_min = 1020;
    st.reverse_cmds.clear();
}

Task *find_task(Store &st, const std::string &tid) {
    std::map<std::string, Task>::iterator it = st.tasks.find(tid);
    if (it == st.tasks.end()) {
        return nullptr;
    }
    return &it->second;
}

std::vector<Task> unscheduled_tasks(const Store &st) {
    std::vector<Task> out;
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        if (it->second.start < 0) {
            out.push_back(it->second);
        }
    }
    return out;
}

long long usable_capacity(const Store &st) {
    long long span = st.close_min - st.open_min;
    long long consumed = 0;
    for (std::size_t i = 0; i < st.breaks.size(); i += 1) {
        consumed += st.breaks[i].end - st.breaks[i].start;
    }
    return span - consumed;
}

bool break_overlap(const Store &st, long long start, long long end) {
    for (std::size_t i = 0; i < st.breaks.size(); i += 1) {
        if (start < st.breaks[i].end && st.breaks[i].start < end) {
            return true;
        }
    }
    return false;
}

bool slot_free(const Store &st, long long start, long long end, const std::string &ignore_id) {
    if (break_overlap(st, start, end)) {
        return false;
    }
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        const Task &task = it->second;
        if (task.start < 0 || task.tid == ignore_id) {
            continue;
        }
        if (start < task.start + task.duration && task.start < end) {
            return false;
        }
    }
    return true;
}

long long blocked_end(const Store &st, long long start, long long end, const std::string &ignore_id) {
    long long jump = -1;
    for (std::size_t i = 0; i < st.breaks.size(); i += 1) {
        if (start < st.breaks[i].end && st.breaks[i].start < end) {
            if (st.breaks[i].end > jump) {
                jump = st.breaks[i].end;
            }
        }
    }
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        const Task &task = it->second;
        if (task.start < 0 || task.tid == ignore_id) {
            continue;
        }
        if (start < task.start + task.duration && task.start < end) {
            long long stop = task.start + task.duration;
            if (stop > jump) {
                jump = stop;
            }
        }
    }
    return jump;
}

bool breaks_outside(const Store &st, long long open_min, long long close_min) {
    for (std::size_t i = 0; i < st.breaks.size(); i += 1) {
        if (st.breaks[i].start < open_min || st.breaks[i].end > close_min) {
            return true;
        }
    }
    return false;
}

bool placements_outside(const Store &st, long long open_min, long long close_min) {
    for (std::map<std::string, Task>::const_iterator it = st.tasks.begin(); it != st.tasks.end(); ++it) {
        const Task &task = it->second;
        if (task.start < 0) {
            continue;
        }
        if (task.start < open_min || task.start + task.duration > close_min) {
            return true;
        }
    }
    return false;
}
