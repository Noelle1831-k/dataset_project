#include "app.hpp"

namespace query {

std::vector<int> filterTasks(const Store &state, const std::string &status) {
    std::vector<int> selected;
    for (std::size_t index = 0; index < state.tasks.size(); index++) {
        const Task &task = state.tasks[index];
        bool match = status == "ALL";
        if (status == "ACTIVE" && task.status == "active") {
            match = true;
        }
        if (status == "PENDING" && task.status == "pending") {
            match = true;
        }
        if (status == "DONE" && task.status == "done") {
            match = true;
        }
        if (match) {
            selected.push_back(static_cast<int>(index));
        }
    }
    return selected;
}

bool isEligible(const Store &state, const Employee &emp, const Task &task) {
    if (emp.skill != task.skill) {
        return false;
    }
    ll futureLoad = store::empLoad(state, emp.id) + task.effort;
    return futureLoad <= emp.capacity;
}

std::vector<int> skillCandidates(const Store &state, const Task &task) {
    std::vector<int> candidates;
    for (std::size_t index = 0; index < state.emps.size(); index++) {
        if (isEligible(state, state.emps[index], task)) {
            candidates.push_back(static_cast<int>(index));
        }
    }
    return candidates;
}

std::vector<std::string> cmdList(const Store &state, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    const std::string status = args[0];
    if (status != "ALL" && status != "ACTIVE" && status != "PENDING" && status != "DONE") {
        return {"ERR ARG"};
    }
    std::vector<int> selected = filterTasks(state, status);
    std::vector<std::string> rows;
    rows.push_back("LIST " + status);
    for (std::size_t index = 0; index < selected.size(); index++) {
        const Task &task = state.tasks[static_cast<std::size_t>(selected[index])];
        std::string line = "TASK " + std::to_string(task.id) + " " + task.project + " " +
                           task.skill + " " + std::to_string(task.effort) + " " +
                           std::to_string(task.priority) + " " + task.status + " " +
                           std::to_string(task.emp);
        rows.push_back(line);
    }
    rows.push_back("END " + std::to_string(selected.size()));
    return rows;
}

}
