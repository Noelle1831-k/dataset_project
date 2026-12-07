#include "common.hpp"

using namespace std;
using namespace engine;

std::vector<Task> engine::plan_order(const std::vector<Task> &tasks) {
    vector<Task> ordered = tasks;
    std::sort(ordered.begin(), ordered.end(), [](const Task &a, const Task &b) {
        if (a.pri != b.pri) {
            return a.pri > b.pri;
        }
        if (a.dur != b.dur) {
            return a.dur < b.dur;
        }
        if (a.start != b.start) {
            return a.start < b.start;
        }
        return a.tid < b.tid;
    });
    return ordered;
}

std::vector<Task> engine::select_for_plan(const Registry &registry, i64 day, i64 limit) {
    vector<Task> eligible;
    for (const Task &task : registry.day_tasks(day)) {
        if (task.state != TaskState::Skipped) {
            eligible.push_back(task);
        }
    }
    vector<Task> ordered = plan_order(eligible);
    if (static_cast<i64>(ordered.size()) > limit) {
        ordered.resize(static_cast<size_t>(limit));
    }
    return ordered;
}

PlanResult engine::build_plan(const std::vector<Task> &tasks) {
    PlanResult result;
    if (tasks.empty()) {
        return result;
    }
    i64 base = tasks[0].start;
    for (const Task &task : tasks) {
        if (task.start < base) {
            base = task.start;
        }
    }
    i64 cursor = base;
    i64 pri_total = 0;
    for (const Task &task : tasks) {
        PlanSlot slot;
        slot.task = task;
        slot.at = cursor;
        result.slots.push_back(slot);
        cursor += task.dur;
        pri_total += task.pri;
    }
    result.total = cursor - base;
    result.finish = cursor;
    result.score = (pri_total * 100) / static_cast<i64>(tasks.size());
    return result;
}

i64 engine::task_score(const Task &task) {
    if (task.state == TaskState::Done) {
        return task.pri * 100 + task.dur / 10;
    }
    if (task.state == TaskState::Pending) {
        return task.pri * 10;
    }
    return 0;
}

std::vector<RankRow> engine::leaderboard(const Registry &registry, i64 limit, bool has_day, i64 day_filter) {
    vector<RankRow> rows;
    for (i64 day : registry.days()) {
        if (has_day && day != day_filter) {
            continue;
        }
        i64 score = 0;
        i64 done = 0;
        i64 total = 0;
        for (const Task &task : registry.day_tasks(day)) {
            score += task_score(task);
            if (task.state == TaskState::Done) {
                ++done;
            }
            ++total;
        }
        RankRow row;
        row.day = day;
        row.score = score;
        row.done = done;
        row.total = total;
        rows.push_back(row);
    }
    std::sort(rows.begin(), rows.end(), [](const RankRow &a, const RankRow &b) {
        if (a.score != b.score) {
            return a.score > b.score;
        }
        return a.day < b.day;
    });
    if (static_cast<i64>(rows.size()) > limit) {
        rows.resize(static_cast<size_t>(limit));
    }
    return rows;
}

std::vector<std::string> engine::render_plan(i64 day, const PlanResult &plan) {
    vector<string> lines;
    lines.push_back(string("OK PLAN day=") + to_string(day) + " count=" + to_string(plan.slots.size())
                    + " total=" + to_string(plan.total) + " finish=" + to_string(plan.finish)
                    + " score=" + to_string(plan.score));
    for (size_t index = 0; index < plan.slots.size(); ++index) {
        const PlanSlot &slot = plan.slots[index];
        lines.push_back(string("SLOT ") + to_string(index + 1) + " " + slot.task.tid
                        + " at=" + to_string(slot.at) + " dur=" + to_string(slot.task.dur)
                        + " pri=" + to_string(slot.task.pri));
    }
    return lines;
}

std::vector<std::string> engine::render_leaderboard(const std::vector<RankRow> &rows) {
    vector<string> lines;
    lines.push_back(string("OK LEADERBOARD count=") + to_string(rows.size()));
    for (size_t index = 0; index < rows.size(); ++index) {
        const RankRow &row = rows[index];
        lines.push_back(string("RANK ") + to_string(index + 1) + " day=" + to_string(row.day)
                        + " score=" + to_string(row.score) + " done=" + to_string(row.done)
                        + " total=" + to_string(row.total));
    }
    return lines;
}
