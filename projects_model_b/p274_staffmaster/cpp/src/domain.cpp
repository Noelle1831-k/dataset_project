#include "common.hpp"
using namespace std;
using namespace engine;

Employee::Employee(string id, string r, i64 s, i64 pay)
    : eid(std::move(id)), role(std::move(r)), skill(s), salary(pay),
      satisfaction(50 + s / 2) {}

i64 Employee::performance() const {
    i64 value = skill - load / 2 + satisfaction / 10;
    if (value < 0) return 0;
    if (value > 100) return 100;
    return value;
}

string Employee::status() const {
    if (performance() >= 80 && satisfaction >= 60) return "STAR";
    if (load > 80 || satisfaction < 45) return "AT_RISK";
    return "ACTIVE";
}

std::optional<Employee> engine::build_employee(const string& eid, const string& role, i64 skill, i64 salary) {
    if (skill < 0 || skill > 100 || salary < 10 || salary > 1000) return std::nullopt;
    if (role != "engineer" && role != "sales" && role != "support") return std::nullopt;
    return Employee(eid, role, skill, salary);
}

string engine::format_employee(const Employee& employee) {
    return "EMP id=" + employee.eid + " role=" + employee.role +
        " skill=" + to_string(employee.skill) + " salary=" + to_string(employee.salary) +
        " load=" + to_string(employee.load) + " perf=" + to_string(employee.performance()) +
        " sat=" + to_string(employee.satisfaction) + " status=" + employee.status();
}
