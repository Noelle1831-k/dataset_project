"use strict";

// Aggregate statistics, median/mean scans and single-line report formatting.

const { idiv, need } = require("./parser");

function stateLine(state, toks) {
  need(toks, 1);
  const parts = [
    "STATE",
    "cash=" + state.cash,
    "cap=" + state.capacity,
    "tick=" + state.tick,
    "emps=" + state.employees.size,
    "skus=" + state.skus.size,
    "stock=" + state.stockTotal(),
    "mkt=" + state.marketing,
    "level=" + state.level(),
    "profit=" + state.profit,
  ];
  return [parts.join(" ")];
}

function skillProfile(state) {
  const values = [];
  for (const empId of state.empIds()) {
    values.push(state.employees.get(empId).skill);
  }
  if (values.length === 0) {
    return [0, 0, 0, 0, 0];
  }
  values.sort((left, right) => left - right);
  let total = 0;
  let stars = 0;
  for (const value of values) {
    total += value;
    if (value >= 90) {
      stars += 1;
    }
  }
  const mean = idiv(total, values.length);
  const median = values[idiv(values.length - 1, 2)];
  return [mean, median, values[0], values[values.length - 1], stars];
}

function statsLine(state, toks) {
  need(toks, 1);
  const profile = skillProfile(state);
  const stock = state.stockTotal();
  const basis = state.basisTotal();
  let util = 0;
  if (state.capacity > 0) {
    util = idiv(stock * 100, state.capacity);
  }
  const parts = [
    "STATS",
    "cash=" + state.cash,
    "revenue=" + state.revenue,
    "profit=" + state.profit,
    "payroll=" + state.payroll(),
    "emps=" + state.employees.size,
    "skus=" + state.skus.size,
    "stock=" + stock,
    "basis=" + basis,
    "avg_skill=" + profile[0],
    "median_skill=" + profile[1],
    "min_skill=" + profile[2],
    "max_skill=" + profile[3],
    "stars=" + profile[4],
    "util=" + util,
    "mkt=" + state.marketing,
    "level=" + state.level(),
    "tick=" + state.tick,
  ];
  return [parts.join(" ")];
}

module.exports = { stateLine, skillProfile, statsLine };
