#include "common.hpp"

using namespace std;

namespace engine {

OperationEngine::OperationEngine(Registry &store, Journal &log)
    : registry(store), journal(log) {}

TestCase OperationEngine::require_case(const string &id) const {
    TestCase item;
    if (registry.find(id, item) != Status::Ok) {
        throw OpsError{"NOTFOUND"};
    }
    return item;
}

vector<string> OperationEngine::create(const vector<string> &args) {
    if (args.size() != 4) {
        throw OpsError{"SYNTAX"};
    }
    TestCase item = build_case(args[0], args[1], args[2], args[3]);
    TestCase existing;
    if (registry.find(item.id, existing) == Status::Ok) {
        throw OpsError{"DUP"};
    }
    journal.push(registry.snapshot());
    registry.add(item);
    vector<string> lines;
    lines.push_back("OK CREATE " + item.id + " " + item.suite + " p=" +
                    to_string(item.priority) + " dur=" + to_string(item.duration_ms));
    return lines;
}

vector<string> OperationEngine::update(const vector<string> &args) {
    if (args.size() != 3) {
        throw OpsError{"SYNTAX"};
    }
    TestCase item = require_case(args[0]);
    string status = decode_status(args[1]);
    i64 duration = decode_int(args[2], 0, kDurationMax);
    journal.push(registry.snapshot());
    TestCase &stored = registry.cases.at(item.id);
    stored.status = status;
    stored.duration_ms = duration;
    stored.attempts += 1;
    vector<string> lines;
    lines.push_back("OK UPDATE " + stored.id + " " + stored.status + " dur=" +
                    to_string(stored.duration_ms) + " attempts=" + to_string(stored.attempts));
    return lines;
}

vector<string> OperationEngine::remove(const vector<string> &args) {
    if (args.size() != 1) {
        throw OpsError{"SYNTAX"};
    }
    TestCase item = require_case(args[0]);
    journal.push(registry.snapshot());
    TestCase dropped;
    registry.remove(item.id, dropped);
    vector<string> lines;
    lines.push_back("OK REMOVE " + item.id + " total=" + to_string(registry.total()));
    return lines;
}

vector<string> OperationEngine::rollback(const vector<string> &args) {
    if (args.size() != 1) {
        throw OpsError{"SYNTAX"};
    }
    i64 steps = decode_int(args[0], 1, kJournalLimit);
    if (journal.empty()) {
        throw OpsError{"EMPTY"};
    }
    if (static_cast<i64>(journal.length()) < steps) {
        throw OpsError{"RANGE"};
    }
    registry.restore(journal.rewind(steps));
    vector<string> lines;
    lines.push_back("OK ROLLBACK " + to_string(steps) + " total=" + to_string(registry.total()));
    return lines;
}

}  // namespace engine
