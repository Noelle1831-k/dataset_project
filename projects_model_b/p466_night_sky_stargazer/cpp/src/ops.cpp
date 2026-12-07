#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

string OperationEngine::registerObject(const vector<string> &args) {
    const Celestial object = buildObject(args);
    if (registry_.contains(object.id)) reject(Status::Exists);
    if (registry_.count() >= 128) reject(Status::Capacity);
    journal_.push(registry_.snapshot());
    registry_.add(object);
    return object.id;
}

string OperationEngine::updateObject(const vector<string> &args) {
    if (args.size() < 2) reject(Status::Syntax);
    const Celestial &current = registry_.get(args[0]);
    vector<pair<string, string>> changes;
    for (size_t i = 1; i < args.size(); ++i) changes.push_back(splitPair(args[i]));
    const Celestial updated = applyFields(current, changes);
    journal_.push(registry_.snapshot());
    registry_.replace(updated);
    return updated.id;
}

string OperationEngine::removeObject(const vector<string> &args) {
    if (args.size() != 1) reject(Status::Syntax);
    registry_.get(args[0]);
    journal_.push(registry_.snapshot());
    registry_.remove(args[0]);
    return args[0];
}

int OperationEngine::rollback(int steps) {
    Snapshot snapshot;
    const Status status = journal_.rollback(steps, snapshot);
    if (status != Status::Ok) reject(status);
    if (steps > 0) registry_.restore(snapshot);
    return steps;
}
