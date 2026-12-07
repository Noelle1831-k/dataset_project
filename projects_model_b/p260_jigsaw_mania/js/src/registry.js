"use strict";

// Indexed board repository with sorted views and independent snapshots.
const { cloneBoard } = require("./domain");

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const items = new Map();

  function add(board) {
    if (items.has(board.id)) return false;
    items.set(board.id, board);
    return true;
  }

  function get(boardId) {
    return items.get(boardId) || null;
  }

  function remove(boardId) {
    return items.delete(boardId);
  }

  function allBoards() {
    const identifiers = Array.from(items.keys()).sort(compareIds);
    return identifiers.map((identifier) => items.get(identifier));
  }

  function snapshot() {
    const copy = new Map();
    for (const [identifier, board] of items) {
      copy.set(identifier, cloneBoard(board));
    }
    return copy;
  }

  function restore(state) {
    items.clear();
    for (const [identifier, board] of state) {
      items.set(identifier, cloneBoard(board));
    }
  }

  return { add, get, remove, allBoards, snapshot, restore };
}

module.exports = { createRegistry };
