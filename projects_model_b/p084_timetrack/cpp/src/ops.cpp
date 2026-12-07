#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

vector<string> OperationEngine::add(
    const string &ident, const string &category, i64 minutes) {
    if (registry_.find(ident) != nullptr) {
        return {statusLine(Status::Exists)};
    }
    if (registry_.activeCount() >= MAX_ACTIVE) {
        return {statusLine(Status::Limit)};
    }
    journal_.record(registry_.snapshot());
    registry_.insert(makeActivity(ident, category, minutes));
    return {"OK ADD " + ident + " " + category + " " + to_string(minutes)};
}

vector<string> OperationEngine::update(const string &ident, i64 minutes) {
    const Activity *found = registry_.find(ident);
    if (found == nullptr) {
        return {statusLine(Status::NotFound)};
    }
    Activity current = *found;
    journal_.record(registry_.snapshot());
    Activity updated = registry_.replaceMinutes(ident, minutes);
    return {"OK UPDATE " + ident + " " + to_string(current.minutes) + " "
            + to_string(updated.minutes)};
}

vector<string> OperationEngine::remove(const string &ident) {
    const Activity *found = registry_.find(ident);
    if (found == nullptr) {
        return {statusLine(Status::NotFound)};
    }
    Activity current = *found;
    journal_.record(registry_.snapshot());
    registry_.remove(ident);
    return {"OK REMOVE " + ident + " " + to_string(current.minutes)};
}

vector<string> OperationEngine::rollback(size_t steps) {
    if (static_cast<i64>(steps) > MAX_ROLLBACK) {
        return {statusLine(Status::Range)};
    }
    size_t applied = journal_.rollback(steps, registry_);
    return {"OK ROLLBACK " + to_string(applied) + " " + to_string(journal_.depth())};
}
