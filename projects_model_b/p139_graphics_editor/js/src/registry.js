"use strict";
// Map-backed entity registry with deterministic ordering and aggregate counts.
const { cloneImage } = require("./domain");

function createRegistry() {
  const items = new Map();
  return {
    contains(id) {
      return items.has(id);
    },
    create(image) {
      if (items.has(image.id)) {
        return false;
      }
      items.set(image.id, image);
      return true;
    },
    get(id) {
      return items.get(id);
    },
    replace(image) {
      items.set(image.id, image);
    },
    allItems() {
      return Array.from(items.values()).sort((left, right) =>
        left.id < right.id ? -1 : left.id > right.id ? 1 : 0);
    },
    activeItems() {
      return this.allItems().filter((image) => image.active);
    },
    counts() {
      let active = 0;
      for (const image of items.values()) {
        if (image.active) {
          active += 1;
        }
      }
      return { total: items.size, active, removed: items.size - active };
    },
    filterCounts() {
      const counts = {};
      for (const image of items.values()) {
        counts[image.filterName] = (counts[image.filterName] || 0) + 1;
      }
      return counts;
    }
  };
}

function activeIds(registry) {
  return registry.activeItems().map((image) => image.id);
}

function replaceSnapshot(registry, snapshot) {
  registry.replace(cloneImage(snapshot));
}

module.exports = { createRegistry, activeIds, replaceSnapshot };
