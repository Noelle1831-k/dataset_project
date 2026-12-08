#include "common.hpp"
using namespace std;
using namespace engine;

string OperationEngine::register_route(const vector<string>& args) {
    Route route;
    if (parse_route(args, route) != Status::Ok) return "ERR SYNTAX";
    if (registry.contains(route.id)) return "ERR EXISTS";
    registry.put(route);
    journal.record(false, Route{}, route);
    return "OK REGISTER " + route.id;
}

string OperationEngine::update_route(const vector<string>& args) {
    string id;
    RouteUpdate fields;
    if (parse_update(args, id, fields) != Status::Ok) return "ERR BAD_ARG";
    const Route* found = registry.find(id);
    if (found == nullptr) return "ERR NOT_FOUND";
    Route old = *found;
    Route fresh = apply_update(old, fields);
    registry.put(fresh);
    journal.record(true, old, fresh);
    return "OK UPDATE " + id;
}

string OperationEngine::remove_route(const vector<string>& args) {
    if (args.size() != 1) return "ERR SYNTAX";
    const Route* found = registry.find(args[0]);
    if (found == nullptr) return "ERR NOT_FOUND";
    Route old = *found;
    registry.remove(args[0]);
    journal.record(true, old, old);
    return "OK REMOVE " + args[0];
}

string OperationEngine::rollback(const vector<string>& args) {
    if (args.size() != 1) return "ERR SYNTAX";
    i64 steps = 0;
    if (lex_integer(args[0], 1, 100, steps) != Status::Ok) return "ERR BAD_ARG";
    if (static_cast<size_t>(steps) > journal.size()) return "ERR EMPTY";
    i64 actual = journal.rollback(registry, steps);
    return "OK ROLLBACK " + to_string(actual);
}
