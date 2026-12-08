#include "common.hpp"
using namespace std;
using namespace engine;

bool engine::matches(const Employee& employee, const FilterSpec& spec) {
    if (spec.has_role && employee.role != spec.role) return false;
    if (employee.skill < (spec.has_min_skill ? spec.min_skill : 0)) return false;
    if (employee.salary > (spec.has_max_salary ? spec.max_salary : 1000)) return false;
    if (employee.load > (spec.has_max_load ? spec.max_load : 100)) return false;
    if (employee.performance() < (spec.has_min_perf ? spec.min_perf : 0)) return false;
    return true;
}

vector<Employee> engine::filter_employees(const vector<Employee>& employees, const FilterSpec& spec) {
    vector<Employee> rows;
    for (const Employee& employee : employees) {
        if (matches(employee, spec)) rows.push_back(employee);
    }
    sort(rows.begin(), rows.end(), [](const Employee& a, const Employee& b) {
        if (a.skill != b.skill) return a.skill > b.skill;
        if (a.salary != b.salary) return a.salary < b.salary;
        return a.eid < b.eid;
    });
    return rows;
}

i64 engine::metric_value(const Employee& employee, const string& metric) {
    if (metric == "skill") return employee.skill;
    if (metric == "perf") return employee.performance();
    if (metric == "sat") return employee.satisfaction;
    return 0;
}

vector<Employee> engine::leaderboard(const vector<Employee>& employees, const LeaderSpec& spec) {
    vector<Employee> ordered = employees;
    sort(ordered.begin(), ordered.end(), [&spec](const Employee& a, const Employee& b) {
        i64 av = metric_value(a, spec.metric);
        i64 bv = metric_value(b, spec.metric);
        if (av != bv) return av > bv;
        return a.eid < b.eid;
    });
    if (static_cast<size_t>(spec.top) < ordered.size()) ordered.resize(static_cast<size_t>(spec.top));
    return ordered;
}
