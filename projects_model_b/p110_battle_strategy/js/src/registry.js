'use strict';

const { makeError } = require('./lexer');
const { cloneUnit } = require('./domain');

function createRegistry() {
  const state = { zones: 0, tick: 0, nextSeq: 1, units: [] };

  function reset(zones) {
    state.zones = zones;
    state.tick = 0;
    state.nextSeq = 1;
    state.units = [];
  }

  function initialized() {
    return state.zones > 0;
  }

  function size() {
    return state.units.length;
  }

  function append(unit) {
    state.units.push(unit);
    state.nextSeq = unit.seq + 1;
  }

  function find(uid) {
    for (let i = 0; i < state.units.length; i += 1) {
      const unit = state.units[i];
      if (unit.uid === uid && unit.active) {
        return unit;
      }
    }
    return undefined;
  }

  function requireUnit(uid) {
    const unit = find(uid);
    if (unit === undefined) {
      throw makeError('NOT_FOUND');
    }
    return unit;
  }

  function activeUnits() {
    return state.units.filter((unit) => unit.active);
  }

  function activeCount() {
    let total = 0;
    state.units.forEach((unit) => {
      if (unit.active) {
        total += 1;
      }
    });
    return total;
  }

  function totalStr(side) {
    let total = 0;
    state.units.forEach((unit) => {
      if (unit.active && (side === undefined || unit.side === side)) {
        total += unit.str;
      }
    });
    return total;
  }

  function totalMorale(side) {
    let total = 0;
    state.units.forEach((unit) => {
      if (unit.active && (side === undefined || unit.side === side)) {
        total += unit.morale;
      }
    });
    return total;
  }

  function zoneCount(zone) {
    let total = 0;
    state.units.forEach((unit) => {
      if (unit.active && unit.zone === zone) {
        total += 1;
      }
    });
    return total;
  }

  function snapshot() {
    return {
      zones: state.zones,
      tick: state.tick,
      nextSeq: state.nextSeq,
      units: state.units.map(cloneUnit),
    };
  }

  function restore(snap) {
    state.zones = snap.zones;
    state.tick = snap.tick;
    state.nextSeq = snap.nextSeq;
    state.units = snap.units.map(cloneUnit);
  }

  return {
    state, reset, initialized, size, append, find, requireUnit,
    activeUnits, activeCount, totalStr, totalMorale, zoneCount, snapshot, restore,
  };
}

module.exports = { createRegistry };
