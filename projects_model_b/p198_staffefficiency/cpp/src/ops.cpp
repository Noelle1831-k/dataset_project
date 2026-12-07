#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Reply OperationEngine::hire(const vector<string> &args) {
    if (args.size() != 3) {
        return {Status::BadArg, "ERR SYNTAX"};
    }
    const string &ident = args[0];
    const string &role = args[1];
    if (!lex_valid_id(ident)) {
        return {Status::BadArg, "ERR ARG"};
    }
    if (!dom_valid_role(role)) {
        return {Status::BadArg, "ERR ROLE"};
    }
    i64 skill = 0;
    if (!lex_parse_int(args[2], 0, 100, skill)) {
        return {Status::BadArg, "ERR RANGE"};
    }
    if (registry_.find(ident) != nullptr) {
        return {Status::BadArg, "ERR EXISTS"};
    }
    journal_.record(registry_.snapshot());
    Employee employee = dom_make_employee(ident, role, static_cast<int>(skill));
    registry_.add(employee);
    return {Status::Ok, "OK HIRE id=" + ident + " role=" + role +
        " skill=" + to_string(skill) + " morale=" + to_string(employee.morale) +
        " load=" + to_string(employee.load) + " eff=" + to_string(dom_efficiency(employee))};
}

Reply OperationEngine::assign(const vector<string> &args) {
    if (args.size() != 2) {
        return {Status::BadArg, "ERR SYNTAX"};
    }
    const string &ident = args[0];
    i64 units = 0;
    bool parsed = lex_parse_int(args[1], 1, 100, units);
    if (!lex_valid_id(ident)) {
        return {Status::BadArg, "ERR ARG"};
    }
    if (!parsed) {
        return {Status::BadArg, "ERR RANGE"};
    }
    Employee *employee = registry_.find(ident);
    if (employee == nullptr) {
        return {Status::NotFound, "ERR NOT_FOUND"};
    }
    journal_.record(registry_.snapshot());
    employee->load = dom_clamp(static_cast<i64>(employee->load) + units, 0, 100);
    return {Status::Ok, "OK ASSIGN id=" + ident + " units=" + to_string(units) +
        " load=" + to_string(employee->load) + " eff=" + to_string(dom_efficiency(*employee)) +
        " status=" + dom_load_status(*employee)};
}

Reply OperationEngine::feedback(const vector<string> &args) {
    if (args.size() != 2) {
        return {Status::BadArg, "ERR SYNTAX"};
    }
    const string &ident = args[0];
    i64 delta = 0;
    bool parsed = lex_parse_int(args[1], -20, 20, delta);
    if (!lex_valid_id(ident)) {
        return {Status::BadArg, "ERR ARG"};
    }
    if (!parsed) {
        return {Status::BadArg, "ERR RANGE"};
    }
    Employee *employee = registry_.find(ident);
    if (employee == nullptr) {
        return {Status::NotFound, "ERR NOT_FOUND"};
    }
    journal_.record(registry_.snapshot());
    employee->morale = dom_clamp(static_cast<i64>(employee->morale) + delta, 0, 100);
    return {Status::Ok, "OK FEEDBACK id=" + ident + " delta=" + to_string(delta) +
        " morale=" + to_string(employee->morale) +
        " eff=" + to_string(dom_efficiency(*employee))};
}

Reply OperationEngine::train(const vector<string> &args) {
    if (args.size() != 2) {
        return {Status::BadArg, "ERR SYNTAX"};
    }
    const string &ident = args[0];
    i64 gain = 0;
    bool parsed = lex_parse_int(args[1], 1, 20, gain);
    if (!lex_valid_id(ident)) {
        return {Status::BadArg, "ERR ARG"};
    }
    if (!parsed) {
        return {Status::BadArg, "ERR RANGE"};
    }
    Employee *employee = registry_.find(ident);
    if (employee == nullptr) {
        return {Status::NotFound, "ERR NOT_FOUND"};
    }
    journal_.record(registry_.snapshot());
    employee->skill = dom_clamp(static_cast<i64>(employee->skill) + gain, 0, 100);
    employee->load = dom_clamp(static_cast<i64>(employee->load) + 5, 0, 100);
    return {Status::Ok, "OK TRAIN id=" + ident + " gain=" + to_string(gain) +
        " skill=" + to_string(employee->skill) + " load=" + to_string(employee->load) +
        " eff=" + to_string(dom_efficiency(*employee))};
}

Reply OperationEngine::rollback(const vector<string> &args) {
    if (args.size() != 1) {
        return {Status::BadArg, "ERR SYNTAX"};
    }
    i64 steps = 0;
    if (!lex_parse_int(args[0], 1, 100, steps)) {
        return {Status::BadArg, "ERR RANGE"};
    }
    if (journal_.depth() == 0) {
        return {Status::Empty, "ERR EMPTY"};
    }
    int actual = journal_.restore(registry_, static_cast<int>(steps));
    return {Status::Ok, "OK ROLLBACK steps=" + to_string(steps) +
        " restored=" + to_string(actual) + " employees=" + to_string(registry_.count())};
}

Reply OperationEngine::apply(const string &command, const vector<string> &args) {
    if (command == "HIRE") {
        return hire(args);
    }
    if (command == "ASSIGN") {
        return assign(args);
    }
    if (command == "FEEDBACK") {
        return feedback(args);
    }
    if (command == "TRAIN") {
        return train(args);
    }
    return rollback(args);
}
