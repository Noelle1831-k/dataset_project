"use strict";

function createRegistry() {
  const items = new Map();
  let total = 0;
  let openCount = 0;
  let quarantinedCount = 0;
  let criticalCount = 0;

  function bump(entity, delta) {
    total += delta;
    if (entity.status === "OPEN") {
      openCount += delta;
    }
    if (entity.status === "QUARANTINED") {
      quarantinedCount += delta;
    }
    if (entity.risk >= 800) {
      criticalCount += delta;
    }
  }

  function get(scanId) {
    return items.get(scanId);
  }

  function exists(scanId) {
    return items.has(scanId);
  }

  function add(entity) {
    if (items.has(entity.scanId)) {
      return false;
    }
    items.set(entity.scanId, entity);
    bump(entity, 1);
    return true;
  }

  function replace(entity) {
    const previous = items.get(entity.scanId);
    if (previous === undefined) {
      return false;
    }
    bump(previous, -1);
    items.set(entity.scanId, entity);
    bump(entity, 1);
    return true;
  }

  function remove(scanId) {
    const entity = items.get(scanId);
    if (entity === undefined) {
      return null;
    }
    items.delete(scanId);
    bump(entity, -1);
    return entity;
  }

  function all() {
    return Array.from(items.values());
  }

  function count() {
    return items.size;
  }

  function counts() {
    return [total, openCount, quarantinedCount, criticalCount];
  }

  return { get, exists, add, replace, remove, all, count, counts };
}

module.exports = { createRegistry };
