"use strict";

const { MAX_BLOCKS } = require("./domain");

function createRegistry() {
  const blocks = new Map();
  const cells = new Map();
  let nextId = 1;

  function add(row, col) {
    if (blocks.size >= MAX_BLOCKS || cells.has(row + ":" + col)) return null;
    const blockId = nextId;
    nextId += 1;
    blocks.set(blockId, [row, col]);
    cells.set(row + ":" + col, blockId);
    return blockId;
  }

  function at(row, col) {
    const blockId = cells.get(row + ":" + col);
    return blockId === undefined ? null : blockId;
  }

  function position(blockId) {
    const pos = blocks.get(blockId);
    return pos === undefined ? null : pos;
  }

  function count() {
    return blocks.size;
  }

  function allIds() {
    return Array.from(blocks.keys()).sort((left, right) => left - right);
  }

  function moveChain(blockIds, dr, dc) {
    for (const blockId of blockIds) {
      const pos = blocks.get(blockId);
      cells.delete(pos[0] + ":" + pos[1]);
    }
    for (const blockId of blockIds) {
      const pos = blocks.get(blockId);
      blocks.set(blockId, [pos[0] + dr, pos[1] + dc]);
    }
    for (const blockId of blockIds) {
      const pos = blocks.get(blockId);
      cells.set(pos[0] + ":" + pos[1], blockId);
    }
  }

  function snapshot() {
    const rows = [];
    for (const [blockId, pos] of blocks.entries()) {
      rows.push([blockId, [pos[0], pos[1]]]);
    }
    return [nextId, rows];
  }

  function restore(snap) {
    blocks.clear();
    cells.clear();
    nextId = snap[0];
    for (const item of snap[1]) {
      const blockId = item[0];
      const pos = item[1];
      blocks.set(blockId, [pos[0], pos[1]]);
      cells.set(pos[0] + ":" + pos[1], blockId);
    }
  }

  return { add, at, position, count, allIds, moveChain, snapshot, restore };
}

module.exports = { createRegistry };
