"use strict";

// Indexed entity repository: Map-backed lookup plus aggregate mode counters.

const domain = require("./domain");

function createRegistry() {
  const items = new Map();
  const modeCounts = { bus: 0, train: 0, taxi: 0 };

  function bump(mode, delta) {
    if (Object.prototype.hasOwnProperty.call(modeCounts, mode)) {
      modeCounts[mode] += delta;
    }
  }

  function add(vehicle) {
    if (items.has(vehicle.vid)) return false;
    items.set(vehicle.vid, vehicle);
    bump(vehicle.mode, 1);
    return true;
  }

  function replace(vehicle) {
    const old = items.get(vehicle.vid);
    if (old === undefined) return add(vehicle);
    if (old.mode !== vehicle.mode) {
      bump(old.mode, -1);
      bump(vehicle.mode, 1);
    }
    items.set(vehicle.vid, vehicle);
    return true;
  }

  function drop(vid) {
    const old = items.get(vid);
    if (old === undefined) return null;
    items.delete(vid);
    bump(old.mode, -1);
    return old;
  }

  function get(vid) {
    const found = items.get(vid);
    return found === undefined ? null : found;
  }

  function has(vid) {
    return items.has(vid);
  }

  function ids() {
    return Array.from(items.keys()).sort();
  }

  function records() {
    return ids().map((vid) => items.get(vid));
  }

  function modeCount(mode) {
    return Object.prototype.hasOwnProperty.call(modeCounts, mode) ? modeCounts[mode] : 0;
  }

  function totalPassengers() {
    let total = 0;
    for (const vehicle of items.values()) total += vehicle.passengers;
    return total;
  }

  return {
    add, replace, drop, get, has, ids, records, modeCount, totalPassengers,
    size: () => items.size,
  };
}

module.exports = { createRegistry, MODES: domain.MODES };
