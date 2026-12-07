// Indexed repository factory with counters and snapshot cloning.
const { cloneUnit } = require("./domain");

function createRegistry() {
  return { units: new Map(), operations: 0, sorties: 0, rollbacks: 0 };
}

function addUnit(registry, unit) {
  if (registry.units.has(unit.ident)) return false;
  registry.units.set(unit.ident, unit);
  return true;
}

function findUnit(registry, ident) {
  return registry.units.get(ident);
}

function orderedUnits(registry) {
  return Array.from(registry.units.keys()).sort().map((key) => registry.units.get(key));
}

function countStatuses(registry) {
  const counts = { ACTIVE: 0, DAMAGED: 0, DOWN: 0 };
  for (const unit of registry.units.values()) counts[unit.status] += 1;
  return counts;
}

function totalScore(registry) {
  let total = 0;
  for (const unit of registry.units.values()) total += unit.score;
  return total;
}

function snapshotRegistry(registry) {
  const units = new Map();
  for (const [key, unit] of registry.units.entries()) units.set(key, cloneUnit(unit));
  return {
    units,
    operations: registry.operations,
    sorties: registry.sorties,
    rollbacks: registry.rollbacks,
  };
}

function restoreRegistry(registry, state) {
  registry.units = new Map();
  for (const [key, unit] of state.units.entries()) registry.units.set(key, cloneUnit(unit));
  registry.operations = state.operations;
  registry.sorties = state.sorties;
  registry.rollbacks = state.rollbacks;
}

function bumpOperations(registry) {
  registry.operations += 1;
}

module.exports = {
  createRegistry, addUnit, findUnit, orderedUnits, countStatuses,
  totalScore, snapshotRegistry, restoreRegistry, bumpOperations,
};
