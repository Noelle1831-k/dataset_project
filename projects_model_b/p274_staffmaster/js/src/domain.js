"use strict";
// Workforce entities, status thresholds and derived integer indicators.
const ROLES = ["engineer", "sales", "support"];
const METRICS = ["skill", "perf", "sat"];

function performance(employee) {
  const value = employee.skill - Math.floor(employee.load / 2) + Math.floor(employee.satisfaction / 10);
  return Math.max(0, Math.min(100, value));
}

function statusOf(employee) {
  if (performance(employee) >= 80 && employee.satisfaction >= 60) return "STAR";
  if (employee.load > 80 || employee.satisfaction < 45) return "AT_RISK";
  return "ACTIVE";
}

function createEmployee(eid, role, skill, salary) {
  return {
    eid, role, skill, salary, load: 0, task: "-", rating: 0,
    satisfaction: 50 + Math.floor(skill / 2), trained: 0, assignments: 0,
  };
}

function buildEmployee(eid, role, skill, salary) {
  if (!ROLES.includes(role)) return null;
  if (skill < 0 || skill > 100 || salary < 10 || salary > 1000) return null;
  return createEmployee(eid, role, skill, salary);
}

function cloneEmployee(employee) {
  return Object.assign({}, employee);
}

function formatEmployee(employee) {
  return `EMP id=${employee.eid} role=${employee.role} skill=${employee.skill} salary=${employee.salary} ` +
    `load=${employee.load} perf=${performance(employee)} sat=${employee.satisfaction} status=${statusOf(employee)}`;
}

module.exports = {
  ROLES, METRICS, performance, statusOf, createEmployee,
  buildEmployee, cloneEmployee, formatEmployee,
};
