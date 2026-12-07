#include "app.hpp"

long long urgency(const Task &task) {
    return task.priority * 100000 + (task.deadline - task.duration);
}

static bool rank_before(const Task &a, const Task &b) {
    long long left = urgency(a);
    long long right = urgency(b);
    if (left != right) {
        return left > right;
    }
    if (a.deadline != b.deadline) {
        return a.deadline < b.deadline;
    }
    return a.tid < b.tid;
}

std::vector<RankRow> rank_pending(Store &st, long long want) {
    std::vector<Task> pending = unscheduled_tasks(st);
    std::sort(pending.begin(), pending.end(), rank_before);
    long long limit = want;
    if (limit > static_cast<long long>(pending.size())) {
        limit = static_cast<long long>(pending.size());
    }
    std::vector<RankRow> rows;
    long long index = 0;
    while (index < limit) {
        RankRow row;
        row.pos = index + 1;
        row.task = pending[static_cast<std::size_t>(index)];
        row.score = urgency(row.task);
        rows.push_back(row);
        index += 1;
    }
    return rows;
}

long long find_earliest_slot(const Store &st, const Task &task) {
    long long latest = st.close_min - task.duration;
    long long deadline_bound = task.deadline - task.duration;
    if (deadline_bound < latest) {
        latest = deadline_bound;
    }
    if (latest < st.open_min) {
        return -1;
    }
    long long cursor = st.open_min;
    while (cursor <= latest) {
        if (slot_free(st, cursor, cursor + task.duration, task.tid)) {
            return cursor;
        }
        long long jump = blocked_end(st, cursor, cursor + task.duration, task.tid);
        if (jump <= cursor) {
            cursor += 1;
            continue;
        }
        cursor = jump;
    }
    return -1;
}
