"use strict";

const { statusOf } = require("./domain");

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const items = new Map();
  let sequence = 0;

  function size() {
    return items.size;
  }

  function nextSequence() {
    sequence += 1;
    return sequence;
  }

  function get(id) {
    return items.has(id) ? items.get(id) : undefined;
  }

  function has(id) {
    return items.has(id);
  }

  function insert(item) {
    items.set(item.id, item);
    return item;
  }

  function remove(id) {
    if (!items.has(id)) {
      return undefined;
    }
    const dropped = items.get(id);
    items.delete(id);
    return dropped;
  }

  function ordered() {
    return Array.from(items.values()).sort(compareIds);
  }

  function ids() {
    return ordered().map((entry) => entry.id);
  }

  function categoryHistogram() {
    const buckets = {};
    for (const entry of items.values()) {
      buckets[entry.category] = (buckets[entry.category] || 0) + 1;
    }
    return buckets;
  }

  function totalUnits() {
    let total = 0;
    for (const entry of items.values()) {
      total += entry.qty;
    }
    return total;
  }

  function totalWorth() {
    let total = 0;
    for (const entry of items.values()) {
      total += entry.value;
    }
    return total;
  }

  function expiredCount(clock) {
    let total = 0;
    for (const entry of items.values()) {
      if (statusOf(entry, clock) === "EXPIRED") {
        total += 1;
      }
    }
    return total;
  }

  return {
    size,
    nextSequence,
    get,
    has,
    insert,
    remove,
    ordered,
    ids,
    categoryHistogram,
    totalUnits,
    totalWorth,
    expiredCount,
  };
}

module.exports = { createRegistry };
