#include "app.hpp"

namespace app {

Request::Request() {
    id = 0;
    days = 0;
    start = 0;
    kind = KIND_ANNUAL;
    status = ST_PENDING;
    priority = 0;
}

Request::Request(int rid, const std::string& owner, int d, int s, int k, int p) {
    id = rid;
    emp = owner;
    days = d;
    start = s;
    kind = k;
    status = ST_PENDING;
    priority = p;
}

int Request::end_day() const {
    return start + days - 1;
}

Request Request::snapshot() const {
    Request copy(id, emp, days, start, kind, priority);
    copy.status = status;
    return copy;
}

Employee::Employee() {
    limit = DEFAULT_LIMIT;
    used = 0;
}

Employee::Employee(const std::string& owner, int cap) {
    emp = owner;
    limit = cap;
    used = 0;
}

int Employee::available() const {
    int rest = limit - used;
    if (rest < 0) {
        return 0;
    }
    return rest;
}

Store::Store() {
    next_id = 1;
}

Request* Store::find_req(int rid) {
    for (std::size_t i = 0; i < requests.size(); i += 1) {
        if (requests[i].id == rid) {
            return &requests[i];
        }
    }
    return NULL;
}

Employee* Store::find_emp(const std::string& emp) {
    for (std::size_t i = 0; i < employees.size(); i += 1) {
        if (employees[i].emp == emp) {
            return &employees[i];
        }
    }
    return NULL;
}

Employee* Store::ensure_emp(const std::string& emp) {
    Employee* found = find_emp(emp);
    if (found != NULL) {
        return found;
    }
    if (static_cast<int>(employees.size()) >= MAX_EMP) {
        return NULL;
    }
    employees.push_back(Employee(emp, DEFAULT_LIMIT));
    return &employees.back();
}

bool Store::insert_req(const Request& row) {
    if (static_cast<int>(requests.size()) >= MAX_REQ) {
        return false;
    }
    requests.push_back(row);
    std::sort(requests.begin(), requests.end(),
              [](const Request& left, const Request& right) {
                  return left.id < right.id;
              });
    return true;
}

bool Store::remove_req(int rid) {
    for (std::size_t i = 0; i < requests.size(); i += 1) {
        if (requests[i].id == rid) {
            requests.erase(requests.begin() + static_cast<long>(i));
            return true;
        }
    }
    return false;
}

int Store::count_status(int status) const {
    int total = 0;
    for (std::size_t i = 0; i < requests.size(); i += 1) {
        if (requests[i].status == status) {
            total += 1;
        }
    }
    return total;
}

}  // namespace app
