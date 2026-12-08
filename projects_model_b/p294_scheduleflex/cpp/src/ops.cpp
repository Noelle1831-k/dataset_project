#include "common.hpp"

namespace engine {

namespace {

std::vector<std::string> commit(Journal &history, const Snapshot &before,
                                const std::string &line) {
    history.push(before);
    return {line};
}

}  // namespace

std::vector<std::string> OperationEngine::registerTask(const Args &args) {
    requireKeys(args, {"id", "name", "prio", "dur", "deadline"});
    std::string id = parseId(args.at("id"));
    std::string name = parseId(args.at("name"));
    i64 prio = parseInt(args.at("prio"));
    i64 dur = parseInt(args.at("dur"));
    i64 deadline = parseInt(args.at("deadline"));
    if (!validValues(name, prio, dur, deadline)) {
        throw ProtocolError("RANGE");
    }
    if (repo.contains(id)) {
        throw ProtocolError("DUPLICATE");
    }
    Snapshot before = repo.snapshot();
    repo.add(Task{id, name, prio, dur, deadline, -1});
    return commit(history, before, "OK REGISTER " + id);
}

std::vector<std::string> OperationEngine::updateTask(const Args &args) {
    requireKeys(args, {"id", "field", "value"});
    std::string id = parseId(args.at("id"));
    const std::string &field = args.at("field");
    if (field != "name" && field != "prio" && field != "dur" && field != "deadline") {
        throw ProtocolError("SYNTAX");
    }
    Task *current = repo.get(id);
    if (current == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    i64 numeric = 0;
    std::string name = current->name;
    if (field == "name") {
        name = parseId(args.at("value"));
    } else {
        numeric = parseInt(args.at("value"));
    }
    Task candidate = current->clone();
    if (field == "name") {
        candidate.name = name;
    } else if (field == "prio") {
        candidate.prio = numeric;
    } else if (field == "dur") {
        candidate.dur = numeric;
    } else {
        candidate.deadline = numeric;
    }
    if (!validValues(candidate.name, candidate.prio, candidate.dur, candidate.deadline)) {
        throw ProtocolError("RANGE");
    }
    if (candidate.scheduled()) {
        bool blocked = !fitsWindow(candidate.start, candidate.dur, repo.windowBegin(),
                                   repo.windowEnd()) ||
                       candidate.endTime() > candidate.deadline ||
                       intervalConflicts(candidate.start, candidate.dur,
                                         repo.reservations(id));
        if (blocked) {
            throw ProtocolError("CONFLICT");
        }
    }
    Snapshot before = repo.snapshot();
    repo.replace(candidate);
    std::string rendered = field == "name" ? name : std::to_string(numeric);
    return commit(history, before, "OK UPDATE " + id + " " + field + "=" + rendered);
}

std::vector<std::string> OperationEngine::removeTask(const Args &args) {
    requireKeys(args, {"id"});
    std::string id = parseId(args.at("id"));
    if (!repo.contains(id)) {
        throw ProtocolError("NOT_FOUND");
    }
    Snapshot before = repo.snapshot();
    repo.remove(id);
    return commit(history, before, "OK REMOVE " + id);
}

std::vector<std::string> OperationEngine::setWindow(const Args &args) {
    requireKeys(args, {"begin", "end"});
    i64 begin = parseInt(args.at("begin"));
    i64 end = parseInt(args.at("end"));
    if (!validWindow(begin, end)) {
        throw ProtocolError("RANGE");
    }
    for (const Task &task : repo.allTasks()) {
        if (task.scheduled() && !fitsWindow(task.start, task.dur, begin, end)) {
            throw ProtocolError("CONFLICT");
        }
    }
    Snapshot before = repo.snapshot();
    repo.setWindow(begin, end);
    return commit(history, before, "OK WINDOW " + std::to_string(begin) + " " +
                                      std::to_string(end));
}

std::vector<std::string> OperationEngine::scheduleTask(const Args &args) {
    requireKeys(args, {"id", "start"});
    std::string id = parseId(args.at("id"));
    Task *task = repo.get(id);
    if (task == nullptr) {
        throw ProtocolError("NOT_FOUND");
    }
    if (task->scheduled()) {
        throw ProtocolError("STATE");
    }
    i64 start = parseInt(args.at("start"));
    if (start < 0 || start > HORIZON_END) {
        throw ProtocolError("RANGE");
    }
    if (!fitsWindow(start, task->dur, repo.windowBegin(), repo.windowEnd())) {
        throw ProtocolError("CONFLICT");
    }
    if (start + task->dur > task->deadline) {
        throw ProtocolError("CONFLICT");
    }
    if (intervalConflicts(start, task->dur, repo.reservations())) {
        throw ProtocolError("CONFLICT");
    }
    Snapshot before = repo.snapshot();
    task->start = start;
    return commit(history, before, "OK SCHEDULE " + id + " " + std::to_string(start) +
                                      " " + std::to_string(task->endTime()));
}

std::vector<std::string> OperationEngine::rollback(const Args &args) {
    requireKeys(args, {}, {"steps"});
    i64 steps = parseInt(args.count("steps") ? args.at("steps") : "1");
    if (steps < 1 || steps > 1000) {
        throw ProtocolError("RANGE");
    }
    size_t applied = 0;
    Snapshot restored;
    if (!history.rollback(static_cast<size_t>(steps), applied, restored)) {
        throw ProtocolError("EMPTY");
    }
    repo.restore(restored);
    return {"OK ROLLBACK " + std::to_string(applied)};
}

}  // namespace engine
