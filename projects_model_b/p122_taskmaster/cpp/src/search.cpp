#include "common.hpp"

using namespace std;
using namespace engine;

string engine::filterTasks(Repository &repo, const unordered_map<string, string> &args) {
    requireKeys(args, {"status", "pri", "tag", "min_dur", "max_dur"});
    string status = args.count("status") ? lowerAscii(args.at("status")) : "";
    if (!status.empty() && status != "pending" && status != "done") {
        throw EngineError(Status::BadArg);
    }
    bool hasPri = args.count("pri") != 0;
    i64 pri = hasPri ? parseUint(args.at("pri"), 1, 5) : 0;
    bool hasTag = args.count("tag") != 0;
    string tag = hasTag ? cleanWord(args.at("tag"), 16) : "";
    i64 low = args.count("min_dur") ? parseUint(args.at("min_dur"), 1, 1440) : 1;
    i64 high = args.count("max_dur") ? parseUint(args.at("max_dur"), 1, 1440) : 1440;
    if (low > high) throw EngineError(Status::BadArg);
    vector<const Task *> selected;
    for (const auto &entry : repo.tasks) {
        const Task &task = entry.second;
        if (!status.empty() && task.status != status) continue;
        if (hasPri && task.pri != pri) continue;
        if (hasTag && task.tag != tag) continue;
        if (task.duration < low || task.duration > high) continue;
        selected.push_back(&task);
    }
    sort(selected.begin(), selected.end(), [](const Task *a, const Task *b) {
        if (a->pri != b->pri) return a->pri > b->pri;
        if (a->slot != b->slot) return a->slot < b->slot;
        return a->taskId < b->taskId;
    });
    i64 total = 0;
    for (const Task *task : selected) total += task->duration;
    ostringstream out;
    out << "FILTER count=" << selected.size() << " total=" << total;
    for (const Task *task : selected) out << "\n" << task->line();
    return out.str();
}

static i64 earliestFit(const vector<pair<i64, i64>> &occupied, i64 duration) {
    i64 cursor = 0;
    for (const auto &span : occupied) {
        if (span.first - cursor >= duration) return cursor;
        if (span.second > cursor) cursor = span.second;
    }
    return 1440 - cursor >= duration ? cursor : -1;
}

struct PlanRow {
    i64 start;
    i64 end;
    i64 taskId;
    i64 pri;
};

string engine::schedule(Repository &repo, const unordered_map<string, string> &args) {
    requireKeys(args, {}, 0);
    vector<const Task *> pending;
    for (const auto &entry : repo.tasks) {
        if (entry.second.status == "pending") pending.push_back(&entry.second);
    }
    sort(pending.begin(), pending.end(), [](const Task *a, const Task *b) {
        if (a->pri != b->pri) return a->pri > b->pri;
        if (a->duration != b->duration) return a->duration < b->duration;
        if (a->slot != b->slot) return a->slot < b->slot;
        return a->taskId < b->taskId;
    });
    vector<pair<i64, i64>> occupied;
    vector<PlanRow> plan;
    i64 unplaced = 0;
    for (const Task *task : pending) {
        i64 start = earliestFit(occupied, task->duration);
        if (start < 0) {
            unplaced += 1;
            continue;
        }
        i64 end = start + task->duration;
        occupied.push_back(make_pair(start, end));
        sort(occupied.begin(), occupied.end());
        plan.push_back(PlanRow{start, end, task->taskId, task->pri});
    }
    sort(plan.begin(), plan.end(), [](const PlanRow &a, const PlanRow &b) {
        if (a.start != b.start) return a.start < b.start;
        return a.taskId < b.taskId;
    });
    i64 makespan = plan.empty() ? 0 : plan.back().end;
    ostringstream out;
    out << "PLAN placed=" << plan.size() << " unplaced=" << unplaced
        << " makespan=" << makespan;
    for (const PlanRow &row : plan) {
        out << "\nSLOT start=" << row.start << " end=" << row.end
            << " id=" << row.taskId << " pri=" << row.pri;
    }
    return out.str();
}
