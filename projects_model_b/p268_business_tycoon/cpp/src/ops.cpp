#include "common.hpp"

namespace engine {

OperationEngine::OperationEngine(JournalLog &journal) : journal_(journal) {}

i64 OperationEngine::capacity(const std::vector<Employee> &employees) {
    i64 total = 30;
    for (const Employee &employee : employees) {
        if (employee.role == "ENG") {
            total += 2 * employee.skill;
        } else if (employee.role == "OPS") {
            total += 3 * employee.skill;
        } else {
            total += 4 * employee.skill;
        }
    }
    return total;
}

std::string OperationEngine::hire(State &state, Registry &registry,
                                  const Employee &employee) {
    ensure_initialized(state);
    if (registry.find(employee.id) != nullptr) {
        throw Failure(Status::Exists);
    }
    if (registry.count() >= MAX_STAFF) {
        throw Failure(Status::Limit);
    }
    journal_.record(state);
    registry.add(employee);
    return "OK HIRED " + canonical(employee) +
           " staff=" + std::to_string(registry.count());
}

std::string OperationEngine::update(State &state, Registry &registry,
                                    const std::string &id, bool has_skill,
                                    i64 skill, bool has_salary, i64 salary) {
    ensure_initialized(state);
    Employee *employee = registry.find(id);
    if (employee == nullptr) {
        throw Failure(Status::NotFound);
    }
    if (!has_skill && !has_salary) {
        throw Failure(Status::BadArg);
    }
    journal_.record(state);
    if (has_skill) {
        employee->skill = skill;
    }
    if (has_salary) {
        employee->salary = salary;
    }
    return "OK UPDATED " + canonical(*employee) +
           " staff=" + std::to_string(registry.count());
}

std::string OperationEngine::remove(State &state, Registry &registry,
                                    const std::string &id) {
    ensure_initialized(state);
    if (registry.find(id) == nullptr) {
        throw Failure(Status::NotFound);
    }
    journal_.record(state);
    Employee removed;
    registry.remove(id, removed);
    return "OK REMOVED id=" + id + " staff=" + std::to_string(registry.count());
}

std::vector<std::string> OperationEngine::step(State &state, Registry &registry,
                                               i64 demand, i64 price,
                                               i64 marketing) {
    ensure_initialized(state);
    journal_.record(state);
    i64 cap = capacity(registry.all());
    i64 reach = demand + marketing / 25;
    i64 sold = std::min(reach, cap);
    if (price > 50) {
        sold = sold * 50 / price;
    }
    i64 revenue = sold * price;
    i64 cost = registry.payroll() + marketing;
    state.capital += revenue - cost;
    state.total_revenue += revenue;
    state.total_cost += cost;
    state.turn += 1;
    std::vector<std::string> lines;
    lines.push_back("OK STEP turn=" + std::to_string(state.turn) +
                    " sold=" + std::to_string(sold) +
                    " revenue=" + std::to_string(revenue) +
                    " cost=" + std::to_string(cost) +
                    " capital=" + std::to_string(state.capital));
    if (registry.count() == 0) {
        lines.push_back("ALERT NO_STAFF");
    }
    if (state.capital < 0) {
        lines.push_back("ALERT LOW_CAPITAL");
    }
    if (reach > cap && sold == cap) {
        lines.push_back("ALERT CAPACITY_LIMIT");
    }
    return lines;
}

} // namespace engine
