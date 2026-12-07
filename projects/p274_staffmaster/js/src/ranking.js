"use strict";

const { clamp, taskBonus } = require("./parser");

function productivity(employee) {
  const base = Math.floor((employee.skill * employee.morale) / 100);
  const bonus = taskBonus(employee.task);
  const drift = Math.floor(Math.abs(employee.hours - 40) / 10);
  return clamp(base + bonus - drift, 0, 120);
}

function compareRanked(left, right) {
  const delta = productivity(right) - productivity(left);
  if (delta !== 0) {
    return delta;
  }
  if (left.eid < right.eid) {
    return -1;
  }
  if (left.eid > right.eid) {
    return 1;
  }
  return 0;
}

function ranked(state) {
  return state.employees.slice().sort(compareRanked);
}

function top(state, count) {
  return ranked(state).slice(0, count);
}

function topLine(state, count) {
  const chosen = top(state, count);
  const parts = chosen.map((employee) => employee.eid + ":" + productivity(employee));
  const suffix = parts.length > 0 ? " " + parts.join(" ") : "";
  return "OK TOP " + chosen.length + suffix;
}

module.exports = { productivity, ranked, top, topLine };
