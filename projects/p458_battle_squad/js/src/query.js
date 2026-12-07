"use strict";

function filteredUnits(state, role, minPower) {
  const result = [];
  for (let i = 0; i < state.units.length; i += 1) {
    const unit = state.units[i];
    if (role !== null && unit.role !== role) {
      continue;
    }
    if (unit.power < minPower) {
      continue;
    }
    result.push(unit);
  }
  return result;
}

function orderedById(state) {
  const result = [];
  for (let i = 0; i < state.units.length; i += 1) {
    result.push(state.units[i]);
  }
  result.sort((a, b) => a.uid - b.uid);
  return result;
}

function countRole(state, role) {
  let total = 0;
  for (let i = 0; i < state.units.length; i += 1) {
    if (state.units[i].role === role) {
      total += 1;
    }
  }
  return total;
}

function deployedUnits(state) {
  const result = [];
  for (let i = 0; i < state.units.length; i += 1) {
    if (state.units[i].deployed) {
      result.push(state.units[i]);
    }
  }
  return result;
}

module.exports = {
  filteredUnits,
  orderedById,
  countRole,
  deployedUnits,
};
