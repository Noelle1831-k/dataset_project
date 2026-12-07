#include "common.hpp"
using namespace std;
using namespace engine;
OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}
string OperationEngine::registerRoute(const Tokens &tokens) {
    Fields fields = lexFields(tokens, REGISTER_KEYS, REGISTER_KEYS);
    Route route = domCreate(fields);
    registry_.add(route);
    journal_.commit("REGISTER " + route.id);
    return "OK REGISTER " + route.id + " score=" + to_string(domScore(route));
}
string OperationEngine::updateRoute(const Tokens &tokens) {
    vector<string> allowed = {"id"};
    allowed.insert(allowed.end(), UPDATE_KEYS.begin(), UPDATE_KEYS.end());
    Fields fields = lexFields(tokens, allowed, {"id"});
    string id = lexId(fields.at("id"));
    fields.erase("id");
    if (fields.empty()) throw Error("ERR_ARG");
    Route route = domUpdate(registry_.get(id), fields);
    registry_.replace(route);
    journal_.commit("UPDATE " + id);
    return "OK UPDATE " + id + " score=" + to_string(domScore(route));
}
string OperationEngine::removeRoute(const Tokens &tokens) {
    Fields fields = lexFields(tokens, {"id"}, {"id"});
    string id = lexId(fields.at("id"));
    registry_.remove(id);
    journal_.commit("REMOVE " + id);
    return "OK REMOVE " + id;
}
string OperationEngine::rollback(const Tokens &tokens) {
    Fields fields = lexFields(tokens, {"n"}, {"n"});
    int steps = lexInt(fields.at("n"), 1, 1000);
    journal_.rollback(steps);
    return "OK ROLLBACK " + to_string(steps)
        + " routes=" + to_string(registry_.count());
}
