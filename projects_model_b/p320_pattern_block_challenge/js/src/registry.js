"use strict";
// Indexed block repository implemented as a module closure.

const { footprint, makeBlock } = require("./domain");

function createRegistry() {
  const index = new Map();
  const order = [];

  function clear() {
    index.clear();
    order.length = 0;
  }

  function add(block) {
    index.set(block.id, block);
    order.push(block.id);
  }

  function has(id) {
    return index.has(id);
  }

  function find(id) {
    return index.get(id);
  }

  function all() {
    const result = [];
    for (let position = 0; position < order.length; position += 1) {
      result.push(index.get(order[position]));
    }
    return result;
  }

  function placed() {
    return all().filter((block) => block.status === "placed");
  }

  function coverage() {
    let total = 0;
    for (const block of placed()) total += block.area;
    return total;
  }

  function placedCount() {
    let total = 0;
    for (const block of index.values()) {
      if (block.status === "placed") total += 1;
    }
    return total;
  }

  function removedCount() {
    let total = 0;
    for (const block of index.values()) {
      if (block.status === "removed") total += 1;
    }
    return total;
  }

  function occupied(ignoreId) {
    const cells = new Set();
    for (const block of placed()) {
      if (block.id === ignoreId) continue;
      for (const cell of footprint(block.kind, block.rot, block.row, block.col)) {
        cells.add(cell[0] + "," + cell[1]);
      }
    }
    return cells;
  }

  function restore(blocks) {
    clear();
    for (const block of blocks) {
      add(makeBlock(block.id, block.kind, block.rot, block.row, block.col, block.status));
    }
  }

  return { clear, add, has, find, all, placed, coverage,
    placedCount, removedCount, occupied, restore };
}

module.exports = { createRegistry };
