"use strict";

const { optionalInt } = require("./lexer");
const { cloneTerritory } = require("./domain");

function createJournal(capacity = 512) {
  const frames = [];

  function capture(registry, turn) {
    const items = registry.allItems().map((territory) => cloneTerritory(territory));
    frames.push({ turn, items });
    if (frames.length > capacity) {
      frames.shift();
    }
  }

  function undo(args) {
    const n = optionalInt(args, "n", 1, 1, 1000);
    if (n > frames.length) {
      return null;
    }
    let restored = null;
    for (let count = 0; count < n; count += 1) {
      restored = frames.pop();
    }
    return restored;
  }

  function clear() {
    frames.length = 0;
  }

  function size() {
    return frames.length;
  }

  return { capture, undo, clear, size };
}

module.exports = { createJournal };
