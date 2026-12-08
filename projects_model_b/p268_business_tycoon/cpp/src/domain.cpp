#include "common.hpp"

namespace engine {

const char *status_code(Status status) {
    switch (status) {
    case Status::Ok:
        return "OK";
    case Status::BadArg:
        return "ARG";
    case Status::Type:
        return "TYPE";
    case Status::Range:
        return "RANGE";
    case Status::Uninit:
        return "UNINIT";
    case Status::NotFound:
        return "NOT_FOUND";
    case Status::Exists:
        return "EXISTS";
    case Status::Limit:
        return "LIMIT";
    case Status::Empty:
        return "EMPTY";
    case Status::Unknown:
        return "UNKNOWN";
    }
    return "ARG";
}

void reset_state(State &state, i64 capital) {
    state.capital = capital;
    state.turn = 0;
    state.initialized = true;
    state.total_revenue = 0;
    state.total_cost = 0;
    state.employees.clear();
}

Snapshot snapshot_state(const State &state) {
    Snapshot copy;
    copy.capital = state.capital;
    copy.turn = state.turn;
    copy.initialized = state.initialized;
    copy.total_revenue = state.total_revenue;
    copy.total_cost = state.total_cost;
    copy.employees = state.employees;
    return copy;
}

void restore_state(State &state, const Snapshot &snapshot) {
    state.capital = snapshot.capital;
    state.turn = snapshot.turn;
    state.initialized = snapshot.initialized;
    state.total_revenue = snapshot.total_revenue;
    state.total_cost = snapshot.total_cost;
    state.employees = snapshot.employees;
}

void ensure_initialized(const State &state) {
    if (!state.initialized) {
        throw Failure(Status::Uninit);
    }
}

Employee create_employee(const std::string &id, const std::string &role,
                         const std::string &skill, const std::string &salary) {
    Employee employee;
    employee.id = parse_id(id);
    employee.role = parse_choice(role, {"ENG", "SALES", "OPS"});
    employee.skill = parse_int(skill, 0, MAX_SKILL);
    employee.salary = parse_int(salary, 0, MAX_SALARY);
    return employee;
}

i64 validate_capital(const std::string &text) {
    return parse_int(text, 0, MAX_CAPITAL);
}

std::string canonical(const Employee &employee) {
    return "id=" + employee.id + " role=" + employee.role +
           " skill=" + std::to_string(employee.skill) +
           " salary=" + std::to_string(employee.salary);
}

} // namespace engine
