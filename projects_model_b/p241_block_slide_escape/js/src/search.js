"use strict";

const { BLOCK, EMPTY, EXIT, PLAYER, WALL, inBounds } = require("./domain");

function filterBlocks(registry, predicate) {
  const accepted = [];
  for (const blockId of registry.allIds()) {
    const pos = registry.position(blockId);
    if (predicate(pos[0], pos[1])) accepted.push([blockId, pos[0], pos[1]]);
  }
  return accepted;
}

function cellType(board, registry, row, col) {
  if (!inBounds(board, row, col)) return WALL;
  if (row === board.player[0] && col === board.player[1]) return PLAYER;
  if (registry.at(row, col) !== null) return BLOCK;
  if (row === board.exit[0] && col === board.exit[1]) return EXIT;
  return EMPTY;
}

function sortedBlocks(registry) {
  const values = filterBlocks(registry, () => true);
  values.sort((left, right) => {
    if (left[1] !== right[1]) return left[1] - right[1];
    if (left[2] !== right[2]) return left[2] - right[2];
    return left[0] - right[0];
  });
  return values;
}

function nearBlocks(registry, row, col, radius, limit) {
  const found = filterBlocks(registry,
    (r, c) => Math.abs(r - row) + Math.abs(c - col) <= radius);
  const ranked = [];
  for (const item of found) {
    const distance = Math.abs(item[1] - row) + Math.abs(item[2] - col);
    ranked.push([distance, item[0], item[1], item[2]]);
  }
  ranked.sort((left, right) => {
    if (left[0] !== right[0]) return left[0] - right[0];
    return left[1] - right[1];
  });
  return ranked.slice(0, limit);
}

function topBlocks(registry, key, limit) {
  const values = filterBlocks(registry, () => true);
  if (key === "col") {
    values.sort((left, right) => {
      if (left[2] !== right[2]) return left[2] - right[2];
      if (left[1] !== right[1]) return left[1] - right[1];
      return left[0] - right[0];
    });
  } else {
    values.sort((left, right) => {
      if (left[1] !== right[1]) return left[1] - right[1];
      if (left[2] !== right[2]) return left[2] - right[2];
      return left[0] - right[0];
    });
  }
  return values.slice(0, limit);
}

module.exports = { filterBlocks, cellType, sortedBlocks, nearBlocks, topBlocks };
