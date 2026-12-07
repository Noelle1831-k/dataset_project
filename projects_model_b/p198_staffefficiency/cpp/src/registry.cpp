#include "common.hpp"

using namespace std;
using namespace engine;

bool Registry::add(const Employee &employee) {
    if (items_.count(employee.ident) != 0) {
        return false;
    }
    items_.emplace(employee.ident, employee);
    return true;
}

Employee *Registry::find(const string &ident) {
    auto entry = items_.find(ident);
    return entry == items_.end() ? nullptr : &entry->second;
}

const Employee *Registry::find(const string &ident) const {
    auto entry = items_.find(ident);
    return entry == items_.end() ? nullptr : &entry->second;
}

size_t Registry::count() const {
    return items_.size();
}

vector<Employee> Registry::all() const {
    vector<Employee> employees;
    for (const auto &entry : items_) {
        employees.push_back(entry.second);
    }
    return employees;
}

vector<Employee> Registry::snapshot() const {
    return all();
}

void Registry::restore(const vector<Employee> &saved) {
    items_.clear();
    for (const Employee &employee : saved) {
        items_.emplace(employee.ident, employee);
    }
}
