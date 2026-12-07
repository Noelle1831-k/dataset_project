#include "common.hpp"

using namespace std;
using namespace engine;

size_t Repository::size() const {
    return tasks.size();
}

void Repository::insert(const Task &task) {
    if (tasks.count(task.taskId) || tasks.size() >= 256) {
        throw EngineError(Status::Limit);
    }
    tasks[task.taskId] = task;
}

Task &Repository::get(i64 taskId) {
    auto found = tasks.find(taskId);
    if (found == tasks.end()) throw EngineError(Status::NotFound);
    return found->second;
}

void Repository::remove(i64 taskId) {
    get(taskId);
    tasks.erase(taskId);
}

Counts Repository::counts() const {
    Counts result;
    for (const auto &entry : tasks) {
        const Task &task = entry.second;
        result.total += 1;
        result.duration += task.duration;
        if (task.status == "done") result.done += 1;
    }
    result.pending = result.total - result.done;
    return result;
}

string Repository::encodeState() const {
    string blob = to_string(nextId);
    for (const auto &entry : tasks) blob += "\n" + entry.second.encode();
    return blob;
}

void Repository::restoreState(const string &blob) {
    tasks.clear();
    vector<string> lines;
    size_t start = 0;
    while (true) {
        size_t newline = blob.find('\n', start);
        lines.push_back(blob.substr(start, newline - start));
        if (newline == string::npos) break;
        start = newline + 1;
    }
    if (lines.empty() || lines[0].empty()) {
        nextId = 1;
        return;
    }
    nextId = stoll(lines[0]);
    for (size_t index = 1; index < lines.size(); index += 1) {
        if (lines[index].empty()) continue;
        Task task = decodeTask(lines[index]);
        tasks[task.taskId] = task;
    }
}
