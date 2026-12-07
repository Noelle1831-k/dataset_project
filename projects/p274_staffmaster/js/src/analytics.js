"use strict";

const { productivity } = require("./ranking");
const { payrollTotal } = require("./store");

function average(values) {
  let total = 0;
  for (const value of values) {
    total += value;
  }
  if (values.length === 0) {
    return 0;
  }
  return Math.floor(total / values.length);
}

function statsLine(state) {
  const count = state.employees.length;
  const skills = state.employees.map((employee) => employee.skill);
  const moods = state.employees.map((employee) => employee.morale);
  const prods = state.employees.map((employee) => productivity(employee));
  const roleTotals = {};
  for (const employee of state.employees) {
    const current = roleTotals[employee.role] === undefined ? 0 : roleTotals[employee.role];
    roleTotals[employee.role] = current + productivity(employee);
  }
  let bestRole = "-";
  let bestTotal = -1;
  const roleNames = Object.keys(roleTotals).sort();
  for (const role of roleNames) {
    if (roleTotals[role] > bestTotal) {
      bestTotal = roleTotals[role];
      bestRole = role;
    }
  }
  let prodTotal = 0;
  for (const value of prods) {
    prodTotal += value;
  }
  return "OK STATS count=" + count + " avg_skill=" + average(skills)
    + " avg_morale=" + average(moods) + " payroll=" + payrollTotal(state)
    + " avg_prod=" + average(prods) + " total_prod=" + prodTotal
    + " top_role=" + bestRole;
}

function stateLine(state) {
  return "OK STATE count=" + state.employees.length + " capacity=" + state.capacity
    + " budget=" + state.budget + " week=" + state.week;
}

function filterLine(found) {
  let text = "OK FILTER " + found.length;
  for (const employee of found) {
    text += " " + employee.eid;
  }
  return text;
}

function tickLine(state, payroll) {
  const prods = state.employees.map((employee) => productivity(employee));
  return "OK TICK week=" + state.week + " payroll=" + payroll
    + " budget=" + state.budget + " avg_prod=" + average(prods);
}

module.exports = { average, statsLine, stateLine, filterLine, tickLine };
