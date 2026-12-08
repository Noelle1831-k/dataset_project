"use strict";

function createJournal() {
  const stacks = new Map();
  return {
    reset(ident, snapshot) { stacks.set(ident, [snapshot]); },
    record(ident, snapshot) {
      const stack = stacks.get(ident);
      if (stack === undefined) stacks.set(ident, [snapshot]);
      else stack.push(snapshot);
    },
    depth(ident) {
      const stack = stacks.get(ident);
      return stack === undefined ? 0 : stack.length - 1;
    },
    undo(ident, count) {
      const stack = stacks.get(ident);
      for (let i = 0; i < count; i += 1) stack.pop();
      return stack[stack.length - 1];
    }
  };
}

module.exports = { createJournal };
