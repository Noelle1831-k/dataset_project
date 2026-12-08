"use strict";

const MAX_TARGETS = 128;

function cloneTarget(target) {
  return Object.assign({}, target);
}

function createRegistry() {
  let items = new Map();
  let added = 0;
  let eliminated = 0;

  return {
    add(target) {
      if (items.has(target.ident)) {
        throw new Error("DUPLICATE");
      }
      if (items.size >= MAX_TARGETS) {
        throw new Error("FULL");
      }
      items.set(target.ident, target);
      added += 1;
    },
    find(ident) {
      return items.get(ident);
    },
    require(ident) {
      const target = items.get(ident);
      if (target === undefined) {
        throw new Error("NOT_FOUND");
      }
      return target;
    },
    activeCount() {
      let count = 0;
      for (const target of items.values()) {
        if (target.status === 0) {
          count += 1;
        }
      }
      return count;
    },
    total() {
      return items.size;
    },
    markEliminated() {
      eliminated += 1;
    },
    snapshot() {
      const saved = new Map();
      for (const [ident, target] of items.entries()) {
        saved.set(ident, cloneTarget(target));
      }
      return saved;
    },
    restore(saved, oldAdded, oldEliminated) {
      items = new Map();
      for (const [ident, target] of saved.entries()) {
        items.set(ident, cloneTarget(target));
      }
      added = oldAdded;
      eliminated = oldEliminated;
    },
    getItems() {
      return items;
    },
    getAdded() {
      return added;
    },
    getEliminated() {
      return eliminated;
    },
  };
}

module.exports = { createRegistry, MAX_TARGETS };
