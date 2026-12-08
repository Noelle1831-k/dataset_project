#include "common.hpp"
using namespace std;
using namespace engine;

i64 engine::median(vector<i64> values) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t middle = values.size() / 2;
    if (values.size() % 2 == 1) return values[middle];
    return (values[middle - 1] + values[middle]) / 2;
}

i64 engine::percentile(vector<i64> values, i64 percent) {
    if (values.empty()) return 0;
    sort(values.begin(), values.end());
    size_t index = static_cast<size_t>((static_cast<i64>(values.size()) * percent) / 100);
    if (index >= values.size()) index = values.size() - 1;
    return values[index];
}

vector<string> engine::summary_lines(const State& state) {
    vector<Employee> employees = state.registry.all();
    i64 count = static_cast<i64>(employees.size());
    i64 payroll = state.registry.payroll();
    vector<i64> skills;
    vector<i64> sats;
    i64 risky = 0;
    i64 star = 0;
    for (const Employee& employee : employees) {
        skills.push_back(employee.skill);
        sats.push_back(employee.satisfaction);
        if (employee.status() == "AT_RISK") risky += 1;
        if (employee.status() == "STAR") star += 1;
    }
    i64 avg_skill = 0;
    i64 avg_sat = 0;
    i64 med = 0;
    i64 p90 = 0;
    if (count > 0) {
        i64 skill_total = 0;
        i64 sat_total = 0;
        for (i64 value : skills) skill_total += value;
        for (i64 value : sats) sat_total += value;
        avg_skill = skill_total / count;
        avg_sat = sat_total / count;
        med = median(skills);
        p90 = percentile(skills, 90);
    }
    string line = "REPORT summary count=" + to_string(count) + " budget=" + to_string(state.budget) +
        " capacity=" + to_string(state.capacity) + " payroll=" + to_string(payroll) +
        " avg_skill=" + to_string(avg_skill) + " avg_sat=" + to_string(avg_sat) +
        " median_skill=" + to_string(med) + " p90_skill=" + to_string(p90) +
        " risky=" + to_string(risky) + " star=" + to_string(star);
    return {line};
}

vector<string> engine::employee_lines(const Employee& employee) { return {format_employee(employee)}; }

vector<string> engine::filter_lines(const vector<Employee>& rows) {
    vector<string> lines = {"REPORT filter count=" + to_string(rows.size())};
    for (const Employee& employee : rows) lines.push_back(format_employee(employee));
    return lines;
}

vector<string> engine::leader_lines(const vector<Employee>& rows, const LeaderSpec& spec) {
    vector<string> lines = {"REPORT leader metric=" + spec.metric + " top=" + to_string(spec.top)};
    i64 rank = 0;
    for (const Employee& employee : rows) {
        rank += 1;
        lines.push_back("RANK n=" + to_string(rank) + " id=" + employee.eid +
            " value=" + to_string(metric_value(employee, spec.metric)));
    }
    return lines;
}
