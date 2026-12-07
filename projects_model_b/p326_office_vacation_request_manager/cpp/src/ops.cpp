#include "common.hpp"

using namespace std;
using namespace engine;

vector<string> OperationEngine::register_employee(const Args &args) {
    require_keys(args, {"emp", "name", "dept", "balance"});
    Employee employee = build_employee(args.at("emp"), args.at("name"),
                                       args.at("dept"),
                                       parse_i64(args.at("balance"), 0, 365));
    if (registry.employees.find(employee.emp) != registry.employees.end()) {
        throw CommandError(Status::Duplicate);
    }
    if (static_cast<int>(registry.employees.size()) >= MAX_EMPLOYEES) {
        throw CommandError(Status::Limit);
    }
    journal.record(registry);
    registry.add_employee(employee);
    return {"OK REGISTER emp=" + employee.emp + " name=" + employee.name +
            " dept=" + employee.dept + " balance=" + to_string(employee.balance)};
}

vector<string> OperationEngine::request_vacation(const Args &args) {
    require_keys(args, {"req", "emp", "start", "days"}, {"reason"});
    const i64 days = parse_i64(args.at("days"), 1, 60);
    const auto found = args.find("reason");
    const string reason = parse_text(found == args.end() ? "PTO" : found->second, 20);
    Request item = build_request(args.at("req"), args.at("emp"),
                                 args.at("start"), days, reason);
    registry.find_employee(item.emp);
    if (registry.requests.find(item.req) != registry.requests.end()) {
        throw CommandError(Status::Duplicate);
    }
    if (static_cast<int>(registry.requests.size()) >= MAX_REQUESTS) {
        throw CommandError(Status::Limit);
    }
    for (const auto &entry : registry.requests) {
        const Request &existing = entry.second;
        if (existing.emp != item.emp) continue;
        if (existing.status != PENDING && existing.status != APPROVED) continue;
        if (item.start_ord <= request_end(existing) &&
            existing.start_ord <= request_end(item)) {
            throw CommandError(Status::Overlap);
        }
    }
    journal.record(registry);
    registry.add_request(item);
    return {"OK REQUEST req=" + item.req + " emp=" + item.emp +
            " start=" + to_string(item.start) + " days=" + to_string(item.days) +
            " reason=" + item.reason + " status=PENDING"};
}

vector<string> OperationEngine::decide(const Args &args) {
    require_keys(args, {"req", "decision", "manager"}, {"note"});
    const string manager = parse_text(args.at("manager"), 16);
    const auto found = args.find("note");
    const string note = parse_text(found == args.end() ? "-" : found->second, 20);
    const string status = parse_decision(args.at("decision"));
    Request &item = registry.find_request(args.at("req"));
    if (item.status != PENDING) throw CommandError(Status::State);
    Employee &employee = registry.find_employee(item.emp);
    if (status == APPROVED && employee.balance < item.days) {
        throw CommandError(Status::Balance);
    }
    journal.record(registry);
    item.status = status;
    item.manager = manager;
    item.note = note;
    if (status == APPROVED) {
        employee.balance -= item.days;
        employee.used += item.days;
    }
    return {"OK DECIDE req=" + item.req + " status=" + item.status +
            " manager=" + manager + " note=" + note +
            " balance=" + to_string(employee.balance) +
            " used=" + to_string(employee.used)};
}

vector<string> OperationEngine::cancel(const Args &args) {
    require_keys(args, {"req", "actor"});
    const string actor = parse_text(args.at("actor"), 16);
    Request &item = registry.find_request(args.at("req"));
    if (item.status != PENDING && item.status != APPROVED) {
        throw CommandError(Status::State);
    }
    if (actor != item.emp) throw CommandError(Status::State);
    Employee &employee = registry.find_employee(item.emp);
    const i64 refunded = item.status == APPROVED ? item.days : 0;
    journal.record(registry);
    item.status = CANCELLED;
    if (refunded > 0) {
        employee.balance += refunded;
        employee.used -= refunded;
    }
    return {"OK CANCEL req=" + item.req + " status=CANCELLED refunded=" +
            to_string(refunded) + " balance=" + to_string(employee.balance) +
            " used=" + to_string(employee.used)};
}

vector<string> OperationEngine::rollback(const Args &args) {
    require_keys(args, {}, {"steps"});
    const auto found = args.find("steps");
    const i64 requested = parse_i64(found == args.end() ? "1" : found->second, 1, 1000);
    const int remaining = journal.rollback(static_cast<int>(requested), registry);
    return {"OK ROLLBACK steps=" + to_string(requested) +
            " journal=" + to_string(remaining)};
}
