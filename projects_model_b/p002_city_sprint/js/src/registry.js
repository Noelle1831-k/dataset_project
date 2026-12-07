"use strict";

const { STATUSES } = require("./domain");

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();
  return {
    add(racer) {
      if (items.has(racer.id)) throw new Error("duplicate");
      items.set(racer.id, racer);
    },
    get(id) {
      return items.get(id);
    },
    all() {
      return Array.from(items.values()).sort((a, b) => compareIds(a.id, b.id));
    },
    size() {
      return items.size;
    },
    snapshot() {
      return Array.from(items.values()).map((racer) => ({ ...racer }));
    },
    restore(snapshot) {
      items.clear();
      for (const racer of snapshot) items.set(racer.id, { ...racer });
    },
    statusCounts() {
      const counts = {};
      for (const status of STATUSES) counts[status] = 0;
      for (const racer of items.values()) counts[racer.status] += 1;
      return counts;
    },
  };
}

module.exports = { createRegistry, compareIds };
