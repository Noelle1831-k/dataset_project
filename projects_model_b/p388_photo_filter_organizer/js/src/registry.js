"use strict";

const { DEFAULT_CATEGORY, STYLES, cloneFilter } = require("./domain");

function createRegistry() {
  // Build a closure-backed repository with insertion ordering and counters.
  const items = new Map();
  let order = [];
  let registrations = 0;
  let updates = 0;
  let removals = 0;

  function size() {
    return items.size;
  }

  function has(fid) {
    return items.has(fid);
  }

  function get(fid) {
    return items.has(fid) ? items.get(fid) : undefined;
  }

  function allIds() {
    return order.slice();
  }

  function insert(record) {
    items.set(record.fid, record);
    order.push(record.fid);
    registrations += 1;
  }

  function replace(record) {
    items.set(record.fid, record);
    updates += 1;
  }

  function remove(fid) {
    if (!items.has(fid)) {
      return false;
    }
    items.delete(fid);
    order = order.filter((value) => value !== fid);
    removals += 1;
    return true;
  }

  function restore(fid, record) {
    // Reinstate a journalled pre-image, or drop the key for a null snapshot.
    if (record === null || record === undefined) {
      items.delete(fid);
      order = order.filter((value) => value !== fid);
      return;
    }
    if (!items.has(fid)) {
      order.push(fid);
    }
    items.set(fid, record);
  }

  function values() {
    const rows = [];
    for (const fid of order) {
      const record = items.get(fid);
      if (record !== undefined) {
        rows.push(record);
      }
    }
    return rows;
  }

  function categoryCounts() {
    // Count live records per category with the uncategorized bucket last.
    const counts = new Map();
    for (const record of values()) {
      const key = record.categoryText();
      counts.set(key, (counts.get(key) || 0) + 1);
    }
    const normal = [];
    for (const [key, count] of counts) {
      if (key !== DEFAULT_CATEGORY) {
        normal.push([key, count]);
      }
    }
    normal.sort((left, right) => (left[0] < right[0] ? -1 : left[0] > right[0] ? 1 : 0));
    const tail = [];
    if (counts.has(DEFAULT_CATEGORY)) {
      tail.push([DEFAULT_CATEGORY, counts.get(DEFAULT_CATEGORY)]);
    }
    return normal.concat(tail);
  }

  function styleCounts() {
    // Count live records per style in fixed enum declaration order.
    const counts = new Map();
    for (const record of values()) {
      counts.set(record.style, (counts.get(record.style) || 0) + 1);
    }
    const rows = [];
    for (const style of STYLES) {
      if (counts.has(style)) {
        rows.push([style, counts.get(style)]);
      }
    }
    return rows;
  }

  function stats() {
    return { registrations, updates, removals, size: items.size };
  }

  return {
    size,
    has,
    get,
    allIds,
    insert,
    replace,
    remove,
    restore,
    values,
    categoryCounts,
    styleCounts,
    stats,
    clone: (record) => cloneFilter(record)
  };
}

module.exports = { createRegistry };
