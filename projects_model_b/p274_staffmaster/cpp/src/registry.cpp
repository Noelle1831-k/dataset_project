#include "common.hpp"
using namespace std;
using namespace engine;

bool Registry::add(const Employee& employee) {
    if (items_.count(employee.eid) != 0) return false;
    items_[employee.eid] = employee;
    return true;
}

const Employee* Registry::get(const string& eid) const {
    auto found = items_.find(eid);
    return found == items_.end() ? nullptr : &found->second;
}

Employee* Registry::get(const string& eid) {
    auto found = items_.find(eid);
    return found == items_.end() ? nullptr : &found->second;
}

bool Registry::contains(const string& eid) const { return items_.count(eid) != 0; }
size_t Registry::count() const { return items_.size(); }

vector<Employee> Registry::all() const {
    vector<Employee> rows;
    for (const auto& entry : items_) rows.push_back(entry.second);
    return rows;
}

i64 Registry::payroll() const {
    i64 total = 0;
    for (const auto& entry : items_) total += entry.second.salary;
    return total;
}

Snapshot Registry::snapshot(i64 budget, i64 capacity, bool initialized) const {
    Snapshot snap;
    snap.items = items_;
    snap.budget = budget;
    snap.capacity = capacity;
    snap.initialized = initialized;
    return snap;
}

void Registry::restore(const Snapshot& snap) { items_ = snap.items; }
