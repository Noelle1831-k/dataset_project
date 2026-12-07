#include "common.hpp"

using namespace std;
using namespace engine;

OperationEngine::OperationEngine(Registry &registry, Journal &journal)
    : registry_(registry), journal_(journal) {}

Status OperationEngine::apply_register(const map<string, string> &args, vector<string> &out) {
    Status status = reject_extra(args, {"emp", "name", "capacity", "skill"});
    if (status != Status::Ok) return status;
    for (const char *key : {"emp", "name", "capacity", "skill"}) {
        if (!has_key(args, key)) return Status::Syntax;
    }
    string emp_id;
    string name;
    i64 capacity = 0;
    i64 skill = 0;
    if (parse_id(args.at("emp"), emp_id) != Status::Ok) return Status::Arg;
    if (parse_name(args.at("name"), name) != Status::Ok) return Status::Arg;
    status = parse_int(args.at("capacity"), 1, 1000, capacity);
    if (status != Status::Ok) return status;
    status = parse_int(args.at("skill"), 1, 100, skill);
    if (status != Status::Ok) return status;
    if (registry_.employee(emp_id) != nullptr) return Status::Duplicate;
    journal_.record(registry_);
    registry_.add_employee(make_employee(emp_id, name, capacity, skill));
    out.push_back("OK REGISTER emp=" + emp_id + " name=" + name + " capacity=" + to_string(capacity) +
                  " skill=" + to_string(skill));
    return Status::Ok;
}

Status OperationEngine::apply_assign(const map<string, string> &args, vector<string> &out) {
    Status status = reject_extra(args, {"task", "emp", "effort", "priority"});
    if (status != Status::Ok) return status;
    for (const char *key : {"task", "emp", "effort", "priority"}) {
        if (!has_key(args, key)) return Status::Syntax;
    }
    string task_id;
    string emp_id;
    i64 effort = 0;
    i64 priority = 0;
    if (parse_id(args.at("task"), task_id) != Status::Ok) return Status::Arg;
    if (parse_id(args.at("emp"), emp_id) != Status::Ok) return Status::Arg;
    status = parse_int(args.at("effort"), 1, 1000, effort);
    if (status != Status::Ok) return status;
    status = parse_int(args.at("priority"), 1, 5, priority);
    if (status != Status::Ok) return status;
    Employee *employee = registry_.employee(emp_id);
    if (employee == nullptr) return Status::NotFound;
    if (registry_.task(task_id) != nullptr) return Status::Duplicate;
    i64 current = registry_.load(emp_id);
    if (!has_room(*employee, current, effort)) return Status::Overload;
    journal_.record(registry_);
    registry_.add_task(make_task(task_id, emp_id, effort, priority));
    i64 load = current + effort;
    out.push_back("OK ASSIGN task=" + task_id + " emp=" + emp_id + " load=" + to_string(load) +
                  " util=" + to_string(utilization(load, employee->capacity)));
    return Status::Ok;
}

Status OperationEngine::apply_update(const map<string, string> &args, vector<string> &out) {
    if (has_key(args, "emp")) {
        Status status = reject_extra(args, {"emp", "capacity"});
        if (status != Status::Ok) return status;
        if (!has_key(args, "capacity")) return Status::Syntax;
        string emp_id;
        i64 capacity = 0;
        if (parse_id(args.at("emp"), emp_id) != Status::Ok) return Status::Arg;
        status = parse_int(args.at("capacity"), 1, 1000, capacity);
        if (status != Status::Ok) return status;
        Employee *employee = registry_.employee(emp_id);
        if (employee == nullptr) return Status::NotFound;
        i64 load = registry_.load(emp_id);
        if (load > capacity) return Status::Overload;
        journal_.record(registry_);
        employee->capacity = capacity;
        out.push_back("OK UPDATE emp=" + emp_id + " capacity=" + to_string(capacity) +
                      " load=" + to_string(load));
        return Status::Ok;
    }
    Status status = reject_extra(args, {"task", "status"});
    if (status != Status::Ok) return status;
    if (!has_key(args, "task") || !has_key(args, "status")) return Status::Syntax;
    string task_id;
    string next_status;
    if (parse_id(args.at("task"), task_id) != Status::Ok) return Status::Arg;
    if (parse_status(args.at("status"), next_status) != Status::Ok) return Status::Arg;
    Task *task = registry_.task(task_id);
    if (task == nullptr) return Status::NotFound;
    if (task->status == next_status) {
        out.push_back("OK UPDATE task=" + task_id + " status=" + next_status + " unchanged=1");
        return Status::Ok;
    }
    i64 load = registry_.load(task->emp_id);
    const Employee *employee = registry_.employee(task->emp_id);
    if (next_status == "OPEN" && (employee == nullptr || load + task->effort > employee->capacity)) {
        return Status::Overload;
    }
    journal_.record(registry_);
    task->status = next_status;
    i64 final_load = next_status == "DONE" ? load - task->effort : load + task->effort;
    out.push_back("OK UPDATE task=" + task_id + " status=" + next_status + " load=" + to_string(final_load));
    return Status::Ok;
}

Status OperationEngine::apply_remove(const map<string, string> &args, vector<string> &out) {
    if (has_key(args, "emp")) {
        Status status = reject_extra(args, {"emp"});
        if (status != Status::Ok) return status;
        string emp_id;
        if (parse_id(args.at("emp"), emp_id) != Status::Ok) return Status::Arg;
        if (registry_.employee(emp_id) == nullptr) return Status::NotFound;
        journal_.record(registry_);
        auto owned = registry_.employee_tasks(emp_id);
        for (const Task *task : owned) registry_.tasks.erase(task->task_id);
        registry_.employees.erase(emp_id);
        out.push_back("OK REMOVE emp=" + emp_id + " tasks=" + to_string(owned.size()));
        return Status::Ok;
    }
    Status status = reject_extra(args, {"task"});
    if (status != Status::Ok) return status;
    if (!has_key(args, "task")) return Status::Syntax;
    string task_id;
    if (parse_id(args.at("task"), task_id) != Status::Ok) return Status::Arg;
    Task *task = registry_.task(task_id);
    if (task == nullptr) return Status::NotFound;
    string owner = task->emp_id;
    journal_.record(registry_);
    registry_.tasks.erase(task_id);
    out.push_back("OK REMOVE task=" + task_id + " emp=" + owner);
    return Status::Ok;
}
