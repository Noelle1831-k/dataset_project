#include "common.hpp"

using namespace std;
using namespace engine;

namespace {

bool bounded(const string &raw, int low, int high, int &out) {
    i64 value = 0;
    if (!Lexer::parseInteger(raw, value) || value < low || value > high) {
        return false;
    }
    out = static_cast<int>(value);
    return true;
}

} // namespace

Status Ops::create(Registry &registry, Journal &journal,
                   const vector<string> &args, string &line) {
    if (args.size() != 5) {
        return Status::Syntax;
    }
    string id = Lexer::canonicalId(args[0]);
    if (id.empty() || !Lexer::validTitle(args[1])) {
        return Status::BadArg;
    }
    int priority = 0, duration = 0, start = 0;
    if (!bounded(args[2], MIN_PRIORITY, MAX_PRIORITY, priority) ||
        !bounded(args[3], MIN_DURATION, MAX_DURATION, duration) ||
        !bounded(args[4], 0, DAY_MINUTES - 1, start)) {
        return Status::BadArg;
    }
    Task task;
    if (!makeTask(id, args[1], priority, duration, start, task)) {
        return Status::BadArg;
    }
    if (registry.find(id) != nullptr) {
        return Status::Exists;
    }
    journal.capture(registry);
    registry.add(task);
    line = "OK REGISTER " + id;
    return Status::Ok;
}

Status Ops::update(Registry &registry, Journal &journal,
                   const vector<string> &args, string &line) {
    if (args.size() < 2) {
        return Status::Syntax;
    }
    string id = Lexer::canonicalId(args[0]);
    if (id.empty()) {
        return Status::BadArg;
    }
    Task *task = registry.find(id);
    if (task == nullptr) {
        return Status::NotFound;
    }
    Task pending = *task;
    for (size_t index = 1; index < args.size(); ++index) {
        string key, raw;
        if (!Lexer::splitPair(args[index], key, raw)) {
            return Status::BadArg;
        }
        if (key == "title") {
            if (!Lexer::validTitle(raw)) return Status::BadArg;
            pending.title = raw;
        } else if (key == "priority") {
            if (!bounded(raw, MIN_PRIORITY, MAX_PRIORITY, pending.priority)) {
                return Status::BadArg;
            }
        } else if (key == "duration") {
            if (!bounded(raw, MIN_DURATION, MAX_DURATION, pending.duration)) {
                return Status::BadArg;
            }
        } else if (key == "start") {
            if (!bounded(raw, 0, DAY_MINUTES - 1, pending.start)) {
                return Status::BadArg;
            }
        } else if (key == "progress") {
            if (!bounded(raw, 0, 100, pending.progress)) {
                return Status::BadArg;
            }
        } else if (key == "status") {
            if (!parseStatus(raw, pending.status)) return Status::BadArg;
        } else {
            return Status::BadArg;
        }
    }
    if (!validSlot(pending.duration, pending.start)) {
        return Status::BadArg;
    }
    if (pending.status == TaskStatus::Done) {
        pending.progress = 100;
    }
    journal.capture(registry);
    *task = pending;
    line = "OK UPDATE " + id;
    return Status::Ok;
}

Status Ops::remove(Registry &registry, Journal &journal,
                   const vector<string> &args, string &line) {
    if (args.size() != 1) {
        return Status::Syntax;
    }
    string id = Lexer::canonicalId(args[0]);
    if (id.empty()) {
        return Status::BadArg;
    }
    if (registry.find(id) == nullptr) {
        return Status::NotFound;
    }
    journal.capture(registry);
    registry.remove(id);
    line = "OK REMOVE " + id;
    return Status::Ok;
}

Status Ops::rollback(Registry &registry, Journal &journal,
                     const vector<string> &args, string &line) {
    if (args.size() != 1) {
        return Status::Syntax;
    }
    i64 count = 0;
    if (!Lexer::parseInteger(args[0], count) || count < 0) {
        return Status::BadArg;
    }
    if (count > journal.size()) {
        return Status::Range;
    }
    journal.rollback(registry, count);
    line = "OK ROLLBACK n=" + to_string(count);
    return Status::Ok;
}
