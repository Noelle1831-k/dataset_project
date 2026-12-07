"use strict";

const { ACTIVE, KIA, restoreUnit, snapshotUnit } = require("./domain");

function createRegistry(initialCapacity) {
  const units = new Map();
  let capacity = initialCapacity || 64;

  function reset(nextCapacity) {
    capacity = nextCapacity || 64;
    units.clear();
  }

  function getUnit(eid) {
    return units.get(eid);
  }

  function addUnit(unit) {
    if (units.size >= capacity) {
      return false;
    }
    units.set(unit.eid, unit);
    return true;
  }

  function removeUnit(eid) {
    return units.delete(eid);
  }

  function orderedUnits() {
    return Array.from(units.values());
  }

  function counts() {
    const rows = orderedUnits();
    const active = rows.filter((unit) => unit.status === ACTIVE).length;
    return { total: rows.length, active, kia: rows.length - active };
  }

  function snapshot() {
    return { capacity, rows: orderedUnits().map(snapshotUnit) };
  }

  function restore(snap) {
    capacity = snap.capacity;
    units.clear();
    snap.rows.forEach((row) => {
      const unit = restoreUnit(row);
      units.set(unit.eid, unit);
    });
  }

  function count() {
    return units.size;
  }

  function capacityValue() {
    return capacity;
  }

  return { reset, getUnit, addUnit, removeUnit, orderedUnits, counts,
    snapshot, restore, count, capacityValue, KIA };
}

module.exports = { createRegistry };
