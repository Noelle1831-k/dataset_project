"use strict";

const domain = require("./domain");

function createRegistry() {
  const units = Object.create(null);
  const zones = {};
  for (const name of domain.ZONE_NAMES) {
    zones[name] = domain.initialZone();
  }
  let tick = 0;

  function add(unit) {
    if (units[unit.callsign] !== undefined) {
      return false;
    }
    units[unit.callsign] = unit;
    return true;
  }

  function get(callsign) {
    return units[callsign];
  }

  function allUnits() {
    return Object.keys(units).sort().map((key) => units[key]);
  }

  function activeCount() {
    let total = 0;
    for (const unit of allUnits()) {
      if (unit.status === domain.STATUS_ACTIVE) {
        total += 1;
      }
    }
    return total;
  }

  function teamUnits(team) {
    return allUnits().filter((unit) => unit.team === team);
  }

  function exportState() {
    return {
      tick,
      units: allUnits().map(domain.cloneUnit),
      zones: domain.cloneZones(zones)
    };
  }

  function restore(snapshot) {
    tick = snapshot.tick;
    for (const key of Object.keys(units)) {
      delete units[key];
    }
    for (const unit of snapshot.units) {
      units[unit.callsign] = domain.cloneUnit(unit);
    }
    for (const name of domain.ZONE_NAMES) {
      zones[name] = {
        pressure: snapshot.zones[name].pressure,
        holder: snapshot.zones[name].holder
      };
    }
  }

  function size() {
    return Object.keys(units).length;
  }

  function bumpTick() {
    tick += 1;
  }

  return {
    units, zones, add, get, allUnits, activeCount, teamUnits,
    exportState, restore, size, bumpTick,
    getTick: () => tick
  };
}

module.exports = { createRegistry };
