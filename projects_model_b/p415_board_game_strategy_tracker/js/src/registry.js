"use strict";

function createRegistry() {
  const items = new Map();
  return {
    has(ident) { return items.has(ident); },
    add(strategy) { items.set(strategy.ident, strategy); },
    get(ident) { return items.get(ident); },
    values() { return Array.from(items.values()); },
    count() { return items.size; },
    totalMoves() {
      let total = 0;
      for (const item of items.values()) total += item.moves;
      return total;
    },
    totalScore() {
      let total = 0;
      for (const item of items.values()) total += item.score;
      return total;
    }
  };
}

module.exports = { createRegistry };
