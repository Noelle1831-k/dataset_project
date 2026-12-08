"use strict";

const { DomainError, createPuzzle, buildPiece, capacity } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function createEngine() {
  let initialized = false;
  let puzzle = null;
  let registry = createRegistry();
  let journal = createJournal();

  function requireBoard() {
    if (!initialized || puzzle === null) throw new DomainError("NO_PUZZLE");
  }

  function snapshot() {
    return {
      puzzle: puzzle.clone(),
      registry: registry.clone(),
      initialized,
    };
  }

  function restore(frame) {
    puzzle = frame.puzzle.clone();
    registry = frame.registry.clone();
    initialized = frame.initialized;
  }

  function captureHistory() {
    journal.capture(snapshot());
  }

  return {
    requireBoard,
    init(rows, cols, cells) {
      const next = createPuzzle(rows, cols, cells);
      puzzle = next;
      registry = createRegistry();
      journal.reset();
      initialized = true;
      return next;
    },
    place(ident, shape, x, y, rot) {
      requireBoard();
      const piece = buildPiece(ident, shape, x, y, rot, puzzle);
      if (registry.size() >= capacity(puzzle)) throw new DomainError("CAPACITY");
      if (registry.contains(ident)) throw new DomainError("DUP");
      if (registry.ownerAt(x, y) !== null) throw new DomainError("COLLISION");
      captureHistory();
      registry.add(piece);
      return piece;
    },
    shift(ident, x, y, rot) {
      requireBoard();
      if (!registry.contains(ident)) throw new DomainError("NOT_FOUND");
      const piece = buildPiece(ident, registry.get(ident).shape, x, y, rot, puzzle);
      if (registry.ownerAt(x, y, ident) !== null) throw new DomainError("COLLISION");
      captureHistory();
      registry.replace(piece);
      return piece;
    },
    remove(ident) {
      requireBoard();
      if (!registry.contains(ident)) throw new DomainError("NOT_FOUND");
      captureHistory();
      return registry.remove(ident);
    },
    undo(steps) {
      requireBoard();
      restore(journal.undo(steps));
      return steps;
    },
    snapshot() {
      return snapshot();
    },
    registry() {
      return registry;
    },
    puzzle() {
      return puzzle;
    },
    alert(fitBp) {
      if (registry.size() >= capacity(puzzle)) return "CAPACITY";
      if (registry.size() > 0 && fitBp < 2500) return "LOW_FIT";
      return "NONE";
    },
  };
}

module.exports = { createEngine };
