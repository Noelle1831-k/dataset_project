#include "common.hpp"

using namespace std;
using namespace engine;

void Registry::add_employee(const Employee &employee) {
    if (employees.find(employee.emp) != employees.end()) {
        throw CommandError(Status::Duplicate);
    }
    if (static_cast<int>(employees.size()) >= MAX_EMPLOYEES) {
        throw CommandError(Status::Limit);
    }
    employees.emplace(employee.emp, employee);
}

void Registry::add_request(const Request &request) {
    if (requests.find(request.req) != requests.end()) {
        throw CommandError(Status::Duplicate);
    }
    if (static_cast<int>(requests.size()) >= MAX_REQUESTS) {
        throw CommandError(Status::Limit);
    }
    requests.emplace(request.req, request);
}

const Employee &Registry::find_employee(const string &emp) const {
    const auto found = employees.find(emp);
    if (found == employees.end()) throw CommandError(Status::NotFound);
    return found->second;
}

Employee &Registry::find_employee(const string &emp) {
    auto found = employees.find(emp);
    if (found == employees.end()) throw CommandError(Status::NotFound);
    return found->second;
}

const Request &Registry::find_request(const string &req) const {
    const auto found = requests.find(req);
    if (found == requests.end()) throw CommandError(Status::NotFound);
    return found->second;
}

Request &Registry::find_request(const string &req) {
    auto found = requests.find(req);
    if (found == requests.end()) throw CommandError(Status::NotFound);
    return found->second;
}

map<string, i64> Registry::counts_by_status() const {
    map<string, i64> counts{{PENDING, 0}, {APPROVED, 0},
                            {REJECTED, 0}, {CANCELLED, 0}};
    for (const auto &entry : requests) counts[entry.second.status] += 1;
    return counts;
}
