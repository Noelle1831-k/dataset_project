#include "common.hpp"

using namespace std;
using namespace engine;

namespace {
bool compareText(const string &left, const string &right) {
    return left < right;
}

bool beforeTasks(Task *left, Task *right, const string &mode) {
    if (mode == "id") return compareText(left->tid, right->tid);
    if (mode == "deadline") {
        if (left->effectiveDeadline() != right->effectiveDeadline()) {
            return left->effectiveDeadline() < right->effectiveDeadline();
        }
        if (left->priority != right->priority) return left->priority > right->priority;
        if (left->score() != right->score()) return left->score() > right->score();
        return compareText(left->tid, right->tid);
    }
    if (mode == "priority") {
        if (left->priority != right->priority) return left->priority > right->priority;
        if (left->score() != right->score()) return left->score() > right->score();
        if (left->effectiveDeadline() != right->effectiveDeadline()) {
            return left->effectiveDeadline() < right->effectiveDeadline();
        }
        return compareText(left->tid, right->tid);
    }
    if (left->score() != right->score()) return left->score() > right->score();
    if (left->priority != right->priority) return left->priority > right->priority;
    if (left->effectiveDeadline() != right->effectiveDeadline()) {
        return left->effectiveDeadline() < right->effectiveDeadline();
    }
    return compareText(left->tid, right->tid);
}
}  // namespace

vector<string> engine::filterTasks(Registry &registry,
        const unordered_map<string, string> &args) {
    requireKeys(args, {"status", "min_priority", "sort", "top"});
    string status = getArg(args, "status", "");
    if (!status.empty() && status != "pending" && status != "active" &&
        status != "done") {
        throw Fault("ARG");
    }
    i64 minimum = decodeInt(getArg(args, "min_priority", "0"));
    string mode = getArg(args, "sort", "score");
    i64 top = decodeInt(getArg(args, "top", "5"));
    if (minimum < 0 || minimum > 9 ||
        (mode != "id" && mode != "deadline" && mode != "priority" && mode != "score") ||
        top < 1 || top > 1000) {
        throw Fault("ARG");
    }
    vector<Task *> matches = registry.byStatus(status);
    matches.erase(remove_if(matches.begin(), matches.end(),
        [minimum](Task *task) { return task->priority < minimum; }), matches.end());
    sort(matches.begin(), matches.end(),
         [&mode](Task *left, Task *right) { return beforeTasks(left, right, mode); });
    size_t shown = static_cast<size_t>(min(top, static_cast<i64>(matches.size())));
    vector<string> lines;
    lines.push_back("OK FILTER count=" + to_string(matches.size()) +
                    " shown=" + to_string(shown));
    for (size_t index = 0; index < shown; ++index) {
        Task *task = matches[index];
        lines.push_back("TASK id=" + task->tid + " name=" + task->name +
            " status=" + task->status() + " priority=" + to_string(task->priority) +
            " duration=" + to_string(task->duration) +
            " progress=" + to_string(task->progress) +
            " deadline=" + to_string(task->deadline) +
            " score=" + to_string(task->score()));
    }
    return lines;
}
