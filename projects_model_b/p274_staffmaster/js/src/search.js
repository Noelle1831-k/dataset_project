"use strict";
// Predicate intersection, multi-key order and top-K projection.
const domain = require("./domain");

function matches(employee, params) {
  if (params.role != null && employee.role !== params.role) return false;
  if (employee.skill < (params.min_skill != null ? params.min_skill : 0)) return false;
  if (employee.salary > (params.max_salary != null ? params.max_salary : 1000)) return false;
  if (employee.load > (params.max_load != null ? params.max_load : 100)) return false;
  if (domain.performance(employee) < (params.min_perf != null ? params.min_perf : 0)) return false;
  return true;
}

function filterEmployees(employees, params) {
  const rows = employees.filter((employee) => matches(employee, params));
  rows.sort((a, b) => {
    if (a.skill !== b.skill) return b.skill - a.skill;
    if (a.salary !== b.salary) return a.salary - b.salary;
    return a.eid < b.eid ? -1 : a.eid > b.eid ? 1 : 0;
  });
  return rows;
}

function metricValue(employee, metric) {
  if (metric === "skill") return employee.skill;
  if (metric === "perf") return domain.performance(employee);
  if (metric === "sat") return employee.satisfaction;
  return null;
}

function leaderboard(employees, params) {
  const metric = params.metric != null ? params.metric : "skill";
  const top = params.top != null ? params.top : 5;
  const ordered = employees.slice().sort((a, b) => {
    const av = metricValue(a, metric);
    const bv = metricValue(b, metric);
    if (av !== bv) return bv - av;
    return a.eid < b.eid ? -1 : a.eid > b.eid ? 1 : 0;
  });
  return ordered.slice(0, top);
}

module.exports = { filterEmployees, metricValue, leaderboard };
