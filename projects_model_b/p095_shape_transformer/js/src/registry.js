"use strict";

const { RECT, CIRCLE, POLYGON, cloneShape } = require("./domain");

const MAX_SHAPES = 256;

function compareId(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const items = new Map();
  return {
    get(ident) {
      return items.has(ident) ? items.get(ident) : null;
    },
    add(shape) {
      if (items.size >= MAX_SHAPES) {
        return false;
      }
      items.set(shape.ident, shape);
      return true;
    },
    remove(ident) {
      if (!items.has(ident)) {
        return null;
      }
      const shape = items.get(ident);
      items.delete(ident);
      return shape;
    },
    count() {
      return items.size;
    },
    ordered() {
      return Array.from(items.values()).sort((a, b) => compareId(a.ident, b.ident));
    },
    snapshot() {
      const copy = {};
      for (const [key, value] of items.entries()) {
        copy[key] = cloneShape(value);
      }
      return copy;
    },
    restore(snapshot) {
      items.clear();
      for (const key of Object.keys(snapshot)) {
        items.set(key, cloneShape(snapshot[key]));
      }
    },
    typeCounts() {
      const counts = { [RECT]: 0, [CIRCLE]: 0, [POLYGON]: 0 };
      for (const shape of items.values()) {
        counts[shape.kind] += 1;
      }
      return counts;
    },
  };
}

module.exports = { MAX_SHAPES, compareId, createRegistry };
