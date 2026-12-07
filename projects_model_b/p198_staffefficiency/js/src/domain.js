"use strict";

const ROLES = ["eng", "sales", "support", "design"];
const INITIAL_MORALE = 70;
const INITIAL_LOAD = 0;
const BANDS = [
  [8000, "ELITE"],
  [6000, "STRONG"],
  [4000, "STEADY"],
  [0, "RISK"],
];

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  return value > high ? high : value;
}

function makeEmployee(ident, role, skill) {
  return { ident, role, skill, morale: INITIAL_MORALE, load: INITIAL_LOAD };
}

function efficiency(employee) {
  const raw = employee.skill * 60 + employee.morale * 40 - employee.load * 25;
  return clamp(raw, 0, 10000);
}

function loadStatus(employee) {
  if (employee.load >= 100) {
    return "OVERLOADED";
  }
  if (employee.load >= 80) {
    return "HIGH_LOAD";
  }
  return "ACTIVE";
}

function bandFor(effBp) {
  for (const pair of BANDS) {
    if (effBp >= pair[0]) {
      return pair[1];
    }
  }
  return "RISK";
}

function cloneEmployee(employee) {
  return {
    ident: employee.ident,
    role: employee.role,
    skill: employee.skill,
    morale: employee.morale,
    load: employee.load,
  };
}

module.exports = { ROLES, clamp, makeEmployee, efficiency, loadStatus, bandFor, cloneEmployee };
