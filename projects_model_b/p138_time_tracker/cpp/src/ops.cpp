#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

OpResult OperationEngine::error(Status status) const {
    return OpResult{status, {"ERR " + met::errorTag(status)}, false};
}

void OperationEngine::record() {
    journal_.record(registry_.snapshot());
}

OpResult OperationEngine::cmdRegister(const vector<string>& args) {
    if (args.size() != 5) {
        return error(Status::Syntax);
    }
    i64 budget = 0;
    i64 alertAt = 0;
    if (!lex::validId(args[0]) || !lex::validName(args[1]) ||
        !lex::validCategory(args[2])) {
        return error(Status::Syntax);
    }
    if (!lex::parseUInt(args[3], lex::kMaxBudget, budget) ||
        !lex::parseUInt(args[4], lex::kMaxBudget, alertAt)) {
        return error(Status::Syntax);
    }
    if (budget < 1 || alertAt > budget) {
        return error(Status::Range);
    }
    if (registry_.has(args[0])) {
        return error(Status::Duplicate);
    }
    if (registry_.count() >= dom::kMaxTasks) {
        return error(Status::Range);
    }
    if (!dom::validRegistration(args[0], args[1], args[2], budget, alertAt)) {
        return error(Status::Range);
    }
    record();
    registry_.add(dom::makeTask(args[0], args[1], args[2], budget, alertAt));
    return OpResult{Status::Ok, {"OK REGISTER " + args[0]}, false};
}

OpResult OperationEngine::cmdStart(const vector<string>& args) {
    if (args.size() != 2) {
        return error(Status::Syntax);
    }
    i64 minute = 0;
    if (!lex::validId(args[0]) ||
        !lex::parseUInt(args[1], lex::kMaxMinute, minute)) {
        return error(Status::Syntax);
    }
    Task* task = registry_.get(args[0]);
    if (task == nullptr) {
        return error(Status::NotFound);
    }
    if (task->running) {
        return error(Status::State);
    }
    record();
    task->running = true;
    task->started = minute;
    return OpResult{Status::Ok,
                    {"OK START " + args[0] + " " + to_string(minute)}, false};
}

OpResult OperationEngine::cmdStop(const vector<string>& args) {
    if (args.size() != 2) {
        return error(Status::Syntax);
    }
    i64 minute = 0;
    if (!lex::validId(args[0]) ||
        !lex::parseUInt(args[1], lex::kMaxMinute, minute)) {
        return error(Status::Syntax);
    }
    Task* task = registry_.get(args[0]);
    if (task == nullptr) {
        return error(Status::NotFound);
    }
    if (!task->running) {
        return error(Status::State);
    }
    if (minute < task->started) {
        return error(Status::Range);
    }
    i64 elapsed = minute - task->started;
    record();
    task->actual += elapsed;
    ++task->sessions;
    task->running = false;
    task->started = -1;
    return OpResult{Status::Ok,
                    {"OK STOP " + args[0] + " " + to_string(elapsed) + " " +
                     to_string(task->actual)}, false};
}

OpResult OperationEngine::cmdRemove(const vector<string>& args) {
    if (args.size() != 1) {
        return error(Status::Syntax);
    }
    if (!lex::validId(args[0])) {
        return error(Status::Syntax);
    }
    if (!registry_.has(args[0])) {
        return error(Status::NotFound);
    }
    record();
    registry_.remove(args[0]);
    return OpResult{Status::Ok, {"OK REMOVE " + args[0]}, false};
}

OpResult OperationEngine::cmdRollback(const vector<string>& args) {
    if (args.size() != 1) {
        return error(Status::Syntax);
    }
    i64 requested = 0;
    if (!lex::parseUInt(args[0], lex::kMaxRollback, requested)) {
        return error(Status::Syntax);
    }
    RewindResult outcome = journal_.rewind(static_cast<int>(requested));
    if (outcome.applied > 0 && outcome.hasTarget) {
        registry_.restore(outcome.target);
    }
    return OpResult{Status::Ok,
                    {"OK ROLLBACK " + to_string(requested) + " " +
                     to_string(outcome.applied)}, false};
}

OpResult OperationEngine::cmdReport(const vector<string>& args) {
    if (args.size() != 1) {
        return error(Status::Syntax);
    }
    const string& selector = args[0];
    if (selector == "ALL") {
        return OpResult{Status::Ok,
                        {met::summaryLine(registry_.allTasks())}, false};
    }
    if (!lex::validId(selector)) {
        return error(Status::Syntax);
    }
    const Task* task = registry_.get(selector);
    if (task == nullptr) {
        return error(Status::NotFound);
    }
    return OpResult{Status::Ok, {met::reportLine(*task)}, false};
}

OpResult OperationEngine::cmdLeaderboard(const vector<string>& args) {
    if (args.size() != 2) {
        return error(Status::Syntax);
    }
    const string& selector = args[0];
    if (selector != "ALL" && !lex::validCategory(selector)) {
        return error(Status::Syntax);
    }
    i64 limitValue = 0;
    if (!lex::parseUInt(args[1], lex::kMaxLeaderboard, limitValue)) {
        return error(Status::Syntax);
    }
    vector<Task> eligible =
        srch::filterCategory(registry_.allTasks(), selector);
    vector<Task> ranked =
        srch::topTasks(eligible, static_cast<int>(limitValue));
    vector<string> lines;
    lines.push_back(met::leaderboardHeader(
        selector, static_cast<int>(ranked.size())));
    for (size_t index = 0; index < ranked.size(); ++index) {
        lines.push_back(met::rankLine(static_cast<int>(index) + 1,
                                     ranked[index]));
    }
    return OpResult{Status::Ok, std::move(lines), false};
}

OpResult OperationEngine::handle(const string& command,
                                 const vector<string>& args) {
    if (command == "REGISTER") {
        return cmdRegister(args);
    }
    if (command == "START") {
        return cmdStart(args);
    }
    if (command == "STOP") {
        return cmdStop(args);
    }
    if (command == "REMOVE") {
        return cmdRemove(args);
    }
    if (command == "ROLLBACK") {
        return cmdRollback(args);
    }
    if (command == "REPORT") {
        return cmdReport(args);
    }
    if (command == "LEADERBOARD") {
        return cmdLeaderboard(args);
    }
    return error(Status::Unknown);
}
