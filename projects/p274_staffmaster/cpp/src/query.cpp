#include "app.hpp"

using namespace std;

bool employeeMatches(const Employee &employee, const string &role,
                     int minSkill, int minMorale) {
    if (role != "ALL" && employee.role != role) {
        return false;
    }
    if (employee.skill < minSkill) {
        return false;
    }
    if (employee.morale < minMorale) {
        return false;
    }
    return true;
}

bool compareEid(const Employee &left, const Employee &right) {
    return left.eid < right.eid;
}

vector<Employee> filterEmployees(const State &state, const string &roleToken,
                                 const string &minSkillToken,
                                 const string &minMoraleToken) {
    string upper = normalizeUpper(roleToken);
    string role = upper == "ALL" ? "ALL" : parseRole(roleToken);
    int minSkill = parseInteger(minSkillToken, 0, 100);
    int minMorale = parseInteger(minMoraleToken, 0, 100);
    vector<Employee> found;
    for (size_t i = 0; i < state.employees.size(); i += 1) {
        if (employeeMatches(state.employees[i], role, minSkill, minMorale)) {
            found.push_back(state.employees[i]);
        }
    }
    sort(found.begin(), found.end(), compareEid);
    return found;
}
