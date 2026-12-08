#include "common.hpp"

namespace engine {

Registry::Registry(std::unordered_map<std::string, Employee> &items)
    : items_(&items) {}

const Employee *Registry::find(const std::string &id) const {
    auto found = items_->find(id);
    return found == items_->end() ? nullptr : &found->second;
}

Employee *Registry::find(const std::string &id) {
    auto found = items_->find(id);
    return found == items_->end() ? nullptr : &found->second;
}

bool Registry::add(const Employee &employee) {
    if (items_->count(employee.id) != 0) {
        return false;
    }
    items_->emplace(employee.id, employee);
    return true;
}

bool Registry::remove(const std::string &id, Employee &removed) {
    auto found = items_->find(id);
    if (found == items_->end()) {
        return false;
    }
    removed = found->second;
    items_->erase(found);
    return true;
}

std::vector<Employee> Registry::all() const {
    std::vector<Employee> result;
    result.reserve(items_->size());
    for (const auto &entry : *items_) {
        result.push_back(entry.second);
    }
    std::sort(result.begin(), result.end(),
              [](const Employee &left, const Employee &right) {
                  return left.id < right.id;
              });
    return result;
}

i64 Registry::count() const {
    return static_cast<i64>(items_->size());
}

i64 Registry::role_count(const std::string &role) const {
    i64 total = 0;
    for (const auto &entry : *items_) {
        if (entry.second.role == role) {
            ++total;
        }
    }
    return total;
}

i64 Registry::payroll() const {
    i64 total = 0;
    for (const auto &entry : *items_) {
        total += entry.second.salary;
    }
    return total;
}

} // namespace engine
