"use strict";

function createRegistry() {
  const pieces = new Map();
  const bySlot = new Map();

  function add(piece) {
    pieces.set(piece.id, piece);
    if (piece.slot > 0) bySlot.set(piece.slot, piece.id);
    return piece;
  }

  function find(id) {
    return pieces.get(id);
  }

  function occupant(slot) {
    const id = bySlot.get(slot);
    return id === undefined ? undefined : pieces.get(id);
  }

  function place(piece, slot, rot) {
    if (bySlot.get(piece.slot) === piece.id) bySlot.delete(piece.slot);
    piece.slot = slot;
    piece.rot = rot;
    piece.moves += 1;
    bySlot.set(slot, piece.id);
    return piece;
  }

  function snapshot() {
    return Array.from(pieces.values(), (piece) => ({ ...piece }));
  }

  function restore(saved) {
    pieces.clear();
    bySlot.clear();
    for (const piece of saved) {
      const copy = { ...piece };
      pieces.set(copy.id, copy);
      if (copy.slot > 0) bySlot.set(copy.slot, copy.id);
    }
  }

  function size() {
    return pieces.size;
  }

  return { pieces, add, find, occupant, place, snapshot, restore, size };
}

module.exports = { createRegistry };
