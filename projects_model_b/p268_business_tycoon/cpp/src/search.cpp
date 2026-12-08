#include "common.hpp"

namespace engine {

std::vector<Employee> filter_staff(const std::vector<Employee> &employees,
                                   const std::string &role) {
    if (role.empty()) {
        return employees;
    }
    std::vector<Employee> selected;
    for (const Employee &employee : employees) {
        if (employee.role == role) {
            selected.push_back(employee);
        }
    }
    return selected;
}

std::vector<Employee> sort_staff(const std::vector<Employee> &employees,
                                 const std::string &sort_key) {
    std::vector<Employee> ordered = employees;
    if (sort_key == "id") {
        std::sort(ordered.begin(), ordered.end(),
                  [](const Employee &left, const Employee &right) {
                      return left.id < right.id;
                  });
        return ordered;
    }
    if (sort_key == "salary") {
        std::sort(ordered.begin(), ordered.end(),
                  [](const Employee &left, const Employee &right) {
                      if (left.salary != right.salary) {
                          return left.salary > right.salary;
                      }
                      if (left.skill != right.skill) {
                          return left.skill > right.skill;
                      }
                      return left.id < right.id;
                  });
        return ordered;
    }
    std::sort(ordered.begin(), ordered.end(),
              [](const Employee &left, const Employee &right) {
                  if (left.skill != right.skill) {
                      return left.skill > right.skill;
                  }
                  if (left.salary != right.salary) {
                      return left.salary > right.salary;
                  }
                  return left.id < right.id;
              });
    return ordered;
}

std::vector<Employee> leaderboard(const std::vector<Employee> &employees,
                                  const std::string &role,
                                  const std::string &sort_key, i64 top) {
    std::vector<Employee> ranked = sort_staff(filter_staff(employees, role), sort_key);
    if (static_cast<i64>(ranked.size()) > top) {
        ranked.resize(static_cast<std::size_t>(top));
    }
    return ranked;
}

} // namespace engine
