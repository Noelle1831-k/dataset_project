#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, JournalLog &journal)
    : registry_(registry), journal_(journal) {}

int OperationEngine::find_slot(const Task &task, int ignore_id) const {
    vector<pair<int, int>> busy;
    for (const Task &other : registry_.active_tasks()) {
        if (other.id == ignore_id || other.slot_start < 0) continue;
        if (overlaps(task.window_start, task.window_end, other.slot_start, slot_end(other))) {
            busy.push_back({other.slot_start, slot_end(other)});
        }
    }
    sort(busy.begin(), busy.end());
    int cursor = task.window_start;
    int limit = task.window_end - task.duration;
    for (const auto &span : busy) {
        if (span.second <= cursor) continue;
        if (span.first > cursor && cursor <= limit && cursor + task.duration <= span.first) {
            return cursor;
        }
        if (span.second > cursor) cursor = span.second;
    }
    return cursor <= limit ? cursor : -1;
}

Reply OperationEngine::register_task(const Task &task) {
    if (registry_.has(task.id)) return error_reply("E_DUP");
    int slot = find_slot(task, -1);
    if (slot < 0) return error_reply("E_FULL");
    vector<Task> before = registry_.snapshot();
    Task stored = task;
    stored.slot_start = slot;
    registry_.add(stored);
    journal_.record(before);
    return ok_reply("OK REGISTER id=" + to_string(stored.id) + " slot=" +
                    to_string(stored.slot_start) + "-" + to_string(slot_end(stored)) +
                    " status=" + stored.status);
}

Reply OperationEngine::update(int id, const TaskPatch &patch) {
    const Task *old = registry_.get(id);
    if (old == nullptr) return error_reply("E_NOTFOUND");
    Task candidate = *old;
    if (patch.has_title) candidate.title = patch.title;
    if (patch.has_priority) candidate.priority = patch.priority;
    if (patch.has_duration) candidate.duration = patch.duration;
    if (patch.has_window) {
        candidate.window_start = patch.window_start;
        candidate.window_end = patch.window_end;
    }
    if (patch.has_category) candidate.category = patch.category;
    if (patch.has_status) candidate.status = patch.status;
    if (candidate.duration > candidate.window_end - candidate.window_start) {
        return error_reply("E_VALUE");
    }
    if (patch.has_duration || patch.has_window || patch.has_status) {
        int slot = find_slot(candidate, id);
        if (slot < 0) return error_reply("E_FULL");
        candidate.slot_start = slot;
    }
    vector<Task> before = registry_.snapshot();
    registry_.replace(candidate);
    journal_.record(before);
    return ok_reply("OK UPDATE id=" + to_string(id) + " slot=" +
                    to_string(candidate.slot_start) + "-" + to_string(slot_end(candidate)) +
                    " status=" + candidate.status);
}

Reply OperationEngine::remove(int id) {
    if (!registry_.has(id)) return error_reply("E_NOTFOUND");
    vector<Task> before = registry_.snapshot();
    registry_.remove(id);
    journal_.record(before);
    return ok_reply("OK REMOVE id=" + to_string(id) +
                    " remaining=" + to_string(registry_.size()));
}
