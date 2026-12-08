"use strict";
// Snapshot journal, deep block copies, and UNDO replay.

const { LexError, needInt } = require("./lexer");
const { makeBlock } = require("./domain");

function createJournal() {
  const stack = [];
  return {
    clear() { stack.length = 0; },
    push(snapshot) { stack.push(snapshot); },
    pop() { return stack.length > 0 ? stack.pop() : null; },
    depth() { return stack.length; },
  };
}

function capture(game) {
  const blocks = [];
  for (const block of game.registry.all()) {
    blocks.push(makeBlock(block.id, block.kind, block.rot, block.row, block.col, block.status));
  }
  return { level: game.level, rows: game.rows, cols: game.cols, blocks };
}

function restore(game, snapshot) {
  game.level = snapshot.level;
  game.rows = snapshot.rows;
  game.cols = snapshot.cols;
  game.registry.restore(snapshot.blocks);
}

function undo(game, args) {
  const steps = needInt(args, "steps", 1);
  if (steps < 1 || steps > 100) throw new LexError("BOUNDS");
  if (game.journal.depth() === 0) throw new LexError("EMPTY");
  const actual = Math.min(steps, game.journal.depth());
  for (let count = 0; count < actual; count += 1) {
    const snapshot = game.journal.pop();
    restore(game, snapshot);
  }
  return "OK UNDO steps=" + actual + " remaining=" + game.journal.depth() +
    " level=" + game.level + " coverage=" + game.registry.coverage() +
    " target=" + (game.rows * game.cols);
}

module.exports = { createJournal, capture, restore, undo };
