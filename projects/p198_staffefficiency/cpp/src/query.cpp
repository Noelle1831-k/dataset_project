#include "app.hpp"

#include <string>
#include <vector>

std::string employeeLine(const Employee &emp) {
    std::string status = emp.task;
    if (status.empty()) {
        status = "-";
    }
    std::string line = "E " + std::to_string(emp.id) + " " + emp.role + " ";
    line += std::to_string(emp.skill) + " " + std::to_string(emp.perf) + " ";
    line += std::to_string(emp.wage) + " " + std::to_string(emp.trainings) + " ";
    line += std::to_string(emp.completed) + " " + status + " ";
    line += std::to_string(emp.priority) + " " + std::to_string(emp.effort);
    return line;
}

std::vector<std::string> listRecords(const State &state) {
    std::vector<std::string> records;
    for (const Employee &emp : sortedEmployees(state)) {
        records.push_back(employeeLine(emp));
    }
    return records;
}

std::vector<Employee> queryRole(const State &state, const std::string &role) {
    std::vector<Employee> matches;
    for (const Employee &emp : sortedEmployees(state)) {
        if (emp.role == role) {
            matches.push_back(emp);
        }
    }
    return matches;
}

bool isIdle(const Employee &emp) {
    if (emp.task == "-" || emp.task.empty()) {
        return true;
    }
    return false;
}
