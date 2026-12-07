"use strict";

function createRegistry() {
  const index = new Map();
  let enrolled = 0;
  let removed = 0;

  function add(device) {
    index.set(device.devId, device);
    enrolled += 1;
    return device;
  }

  function get(devId) {
    return index.has(devId) ? index.get(devId) : null;
  }

  function has(devId) {
    return index.has(devId);
  }

  function remove(devId) {
    if (!index.has(devId)) {
      return false;
    }
    index.delete(devId);
    removed += 1;
    return true;
  }

  function restore(device) {
    index.set(device.devId, device);
    return device;
  }

  function size() {
    return index.size;
  }

  function ordered() {
    const ids = Array.from(index.keys()).sort();
    const rows = [];
    for (let i = 0; i < ids.length; i += 1) {
      rows.push(index.get(ids[i]));
    }
    return rows;
  }

  function totalThreats() {
    let summary = 0;
    index.forEach((device) => {
      summary += device.threats;
    });
    return summary;
  }

  function blockedCount() {
    let count = 0;
    index.forEach((device) => {
      if (device.blocked === 1) {
        count += 1;
      }
    });
    return count;
  }

  return {
    add,
    get,
    has,
    remove,
    restore,
    size,
    ordered,
    totalThreats,
    blockedCount,
    stats: () => ({ enrolled, removed }),
  };
}

module.exports = { createRegistry };
