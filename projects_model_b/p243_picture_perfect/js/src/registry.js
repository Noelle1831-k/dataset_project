"use strict";
// Indexed tile repository with id/slot uniqueness and live aggregate counters.

function createRegistry() {
  const byId = new Map();
  const bySlot = new Map();
  let placedCount = 0;

  function slotKey(row, col) {
    return `${row},${col}`;
  }

  function add(piece) {
    if (byId.has(piece.id)) {
      return "DUPLICATE_ID";
    }
    const key = slotKey(piece.row, piece.col);
    if (bySlot.has(key)) {
      return "SLOT_TAKEN";
    }
    byId.set(piece.id, piece);
    bySlot.set(key, piece);
    if (piece.placed) {
      placedCount += 1;
    }
    return null;
  }

  function get(id) {
    return byId.get(id) || null;
  }

  function at(row, col) {
    return bySlot.get(slotKey(row, col)) || null;
  }

  function ids() {
    return Array.from(byId.keys()).sort((left, right) => left - right);
  }

  function pieces() {
    return ids().map((id) => byId.get(id));
  }

  function mark(piece, flag) {
    if (piece.placed !== flag) {
      placedCount += flag ? 1 : -1;
    }
    piece.placed = flag;
  }

  function placedPieces() {
    return pieces().filter((piece) => piece.placed);
  }

  function recount() {
    placedCount = pieces().filter((piece) => piece.placed).length;
  }

  function counters() {
    const total = byId.size;
    return { pieces: total, placed: placedCount, idle: total - placedCount };
  }

  return { add, get, at, lookup: () => at, ids, pieces, mark, placedPieces, recount, counters };
}

module.exports = { createRegistry };
