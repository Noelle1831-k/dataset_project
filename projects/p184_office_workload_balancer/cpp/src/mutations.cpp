#include "app.hpp"

namespace mutations {

std::vector<std::string> cmdAdd(Store &state, const std::vector<std::string> &args) {
    Employee record;
    std::string error;
    if (!parser::validateEmployeeArgs(args, record, error)) {
        return {"ERR " + error};
    }
    if (store::findEmp(state, record.id) >= 0) {
        return {"ERR DUP_EMP"};
    }
    history::recordEmpAdd(state, record);
    store::insertEmp(state, record);
    return {"OK EMP " + std::to_string(record.id)};
}

std::vector<std::string> cmdTask(Store &state, const std::vector<std::string> &args) {
    Task record;
    std::string error;
    if (!parser::validateTaskArgs(args, record, error)) {
        return {"ERR " + error};
    }
    if (store::findTask(state, record.id) >= 0) {
        return {"ERR DUP_TASK"};
    }
    history::recordTaskAdd(state, record);
    store::insertTask(state, record);
    return {"OK TASK " + std::to_string(record.id) + " PENDING"};
}

std::vector<std::string> cmdSet(Store &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR SYNTAX"};
    }
    int taskId = 0;
    int empId = 0;
    if (!parser::parseInteger(args[0], 1, 1000000, taskId) ||
        !parser::parseInteger(args[1], 1, 1000000, empId)) {
        return {"ERR ARG"};
    }
    int taskIndex = store::findTask(state, taskId);
    if (taskIndex < 0) {
        return {"ERR NO_TASK"};
    }
    Task &task = state.tasks[taskIndex];
    if (task.status == "done") {
        return {"ERR BAD_STATE"};
    }
    int empIndex = store::findEmp(state, empId);
    if (empIndex < 0) {
        return {"ERR NO_EMP"};
    }
    const Employee &emp = state.emps[empIndex];
    if (emp.skill != task.skill) {
        return {"ERR SKILL"};
    }
    ll load = store::empLoad(state, empId);
    bool unchanged = task.status == "active" && task.emp == empId;
    if (!unchanged && load + task.effort > emp.capacity) {
        return {"ERR CAPACITY"};
    }
    history::recordTaskChange(state, task);
    task.emp = empId;
    task.status = "active";
    return {"OK TASK " + std::to_string(taskId) + " EMP " + std::to_string(empId)};
}

std::vector<std::string> cmdAuto(Store &state, const std::vector<std::string> &args) {
    int taskId = 0;
    std::string error;
    if (!parser::parseTaskId(args, taskId, error)) {
        return {"ERR " + error};
    }
    int taskIndex = store::findTask(state, taskId);
    if (taskIndex < 0) {
        return {"ERR NO_TASK"};
    }
    Task &task = state.tasks[taskIndex];
    if (task.status != "pending") {
        return {"ERR BAD_STATE"};
    }
    std::vector<int> candidates = query::skillCandidates(state, task);
    if (candidates.empty()) {
        return {"ERR NOMATCH"};
    }
    int bestIndex = candidates[0];
    for (std::size_t i = 1; i < candidates.size(); i++) {
        int candidateIndex = candidates[i];
        ll load = store::empLoad(state, state.emps[candidateIndex].id);
        ll bestLoad = store::empLoad(state, state.emps[bestIndex].id);
        if (load < bestLoad) {
            bestIndex = candidateIndex;
        } else if (load == bestLoad && state.emps[candidateIndex].id < state.emps[bestIndex].id) {
            bestIndex = candidateIndex;
        }
    }
    history::recordTaskChange(state, task);
    task.emp = state.emps[bestIndex].id;
    task.status = "active";
    return {"OK TASK " + std::to_string(taskId) + " EMP " + std::to_string(task.emp)};
}

std::vector<std::string> cmdDone(Store &state, const std::vector<std::string> &args) {
    int taskId = 0;
    std::string error;
    if (!parser::parseTaskId(args, taskId, error)) {
        return {"ERR " + error};
    }
    int taskIndex = store::findTask(state, taskId);
    if (taskIndex < 0) {
        return {"ERR NO_TASK"};
    }
    Task &task = state.tasks[taskIndex];
    if (task.status != "active") {
        return {"ERR BAD_STATE"};
    }
    history::recordTaskChange(state, task);
    task.status = "done";
    return {"OK TASK " + std::to_string(taskId) + " DONE"};
}

std::vector<std::string> cmdDelete(Store &state, const std::vector<std::string> &args) {
    int taskId = 0;
    std::string error;
    if (!parser::parseTaskId(args, taskId, error)) {
        return {"ERR " + error};
    }
    int taskIndex = store::findTask(state, taskId);
    if (taskIndex < 0) {
        return {"ERR NO_TASK"};
    }
    Task task = state.tasks[taskIndex];
    history::recordTaskDelete(state, task);
    store::removeTask(state, taskId);
    return {"OK DEL " + std::to_string(taskId)};
}

}
