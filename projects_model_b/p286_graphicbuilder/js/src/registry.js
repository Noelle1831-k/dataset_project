"use strict";
const domain = require("./domain");

const CAPACITY = 512;

function createRegistry() {
  const items = new Map();
  return {
    add(shape) {
      if (items.has(shape.id) || items.size >= CAPACITY) return false;
      items.set(shape.id, shape);
      return true;
    },
    find(id) {
      return items.get(id);
    },
    remove(id) {
      return items.delete(id);
    },
    allShapes() {
      return Array.from(items.keys()).sort((a, b) => a - b)
        .map((id) => items.get(id));
    },
    snapshot() {
      const state = new Map();
      items.forEach((shape, id) => state.set(id, domain.cloneShape(shape)));
      return state;
    },
    restore(state) {
      items.clear();
      state.forEach((shape, id) => items.set(id, domain.cloneShape(shape)));
    },
    counters() {
      let totalArea = 0;
      let totalFill = 0;
      items.forEach((shape) => {
        totalArea += domain.areaOf(shape);
        totalFill += shape.fill;
      });
      return { count: items.size, totalArea, totalFill };
    },
    size() {
      return items.size;
    },
  };
}

module.exports = { CAPACITY, createRegistry };
