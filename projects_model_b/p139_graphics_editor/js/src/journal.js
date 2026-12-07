"use strict";
// Per-document snapshot stacks with bounded multi-step restoration.
const { cloneImage } = require("./domain");

function createJournal() {
  const history = new Map();
  return {
    record(image) {
      if (!history.has(image.id)) {
        history.set(image.id, []);
      }
      history.get(image.id).push(cloneImage(image));
    },
    depth(id) {
      const stack = history.get(id);
      return stack === undefined ? 0 : stack.length;
    },
    clear(id) {
      history.delete(id);
    },
    rewind(registry, id, steps) {
      const stack = history.get(id);
      if (stack === undefined || stack.length === 0) {
        return "EMPTY";
      }
      if (steps < 1) {
        return "RANGE";
      }
      if (steps > stack.length) {
        return "LIMIT";
      }
      const snapshot = stack[stack.length - steps];
      stack.length -= steps;
      registry.replace(cloneImage(snapshot));
      return null;
    }
  };
}

function journalDepth(journal, id) {
  return journal.depth(id);
}

module.exports = { createJournal, journalDepth };
