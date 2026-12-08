"use strict";

const { SIDES, MAX_UNITS, cloneUnit, isActive } = require("./domain");

function emptyTotals() {
  return {
    blue: { score: 0, kills: 0, damage: 0 },
    red: { score: 0, kills: 0, damage: 0 }
  };
}

function createRegistry() {
  const registry = {
    initialized: false,
    width: 0,
    height: 0,
    units: new Map(),
    totals: emptyTotals(),

    initialize: function (width, height) {
      registry.initialized = true;
      registry.width = width;
      registry.height = height;
      registry.units = new Map();
      registry.totals = emptyTotals();
    },

    add: function (unit) {
      registry.units.set(unit.id, unit);
    },

    get: function (id) {
      return registry.units.get(id);
    },

    isFull: function () {
      return registry.units.size >= MAX_UNITS;
    },

    occupantAt: function (x, y, excludeId) {
      for (const unit of registry.units.values()) {
        if (isActive(unit) && unit.id !== excludeId &&
            unit.x === x && unit.y === y) return unit.id;
      }
      return undefined;
    },

    activeCount: function (side) {
      let count = 0;
      for (const unit of registry.units.values()) {
        if (isActive(unit) && (side === undefined || unit.side === side)) {
          count += 1;
        }
      }
      return count;
    },

    scoreLine: function (side) {
      const total = registry.totals[side];
      return {
        side: side, score: total.score, kills: total.kills,
        damage: total.damage, active: registry.activeCount(side)
      };
    },

    snapshot: function () {
      const units = new Map();
      for (const [id, unit] of registry.units.entries()) {
        units.set(id, cloneUnit(unit));
      }
      return {
        width: registry.width,
        height: registry.height,
        initialized: registry.initialized,
        units: units,
        totals: {
          blue: Object.assign({}, registry.totals.blue),
          red: Object.assign({}, registry.totals.red)
        }
      };
    },

    restore: function (snapshot) {
      registry.width = snapshot.width;
      registry.height = snapshot.height;
      registry.initialized = snapshot.initialized;
      registry.units = new Map();
      for (const [id, unit] of snapshot.units.entries()) {
        registry.units.set(id, cloneUnit(unit));
      }
      registry.totals = {
        blue: Object.assign({}, snapshot.totals.blue),
        red: Object.assign({}, snapshot.totals.red)
      };
    }
  };
  return registry;
}

module.exports = { createRegistry };
