"use strict";

function createJournal(cap) {
  const depthCap = cap === undefined ? 64 : cap;
  const stacks = new Map();
  let reverted = 0;

  function record(layoutId, kind, frames) {
    const stack = stacks.get(layoutId) || [];
    stack.push({ kind, frames });
    if (stack.length > depthCap) {
      stack.shift();
    }
    stacks.set(layoutId, stack);
    return stack.length;
  }

  function undo(layoutId) {
    const stack = stacks.get(layoutId);
    if (!stack || stack.length === 0) {
      return null;
    }
    const entry = stack.pop();
    reverted += 1;
    return entry;
  }

  function depth(layoutId) {
    const stack = stacks.get(layoutId);
    return stack ? stack.length : 0;
  }

  function lastKind(layoutId) {
    const stack = stacks.get(layoutId);
    if (!stack || stack.length === 0) {
      return null;
    }
    return stack[stack.length - 1].kind;
  }

  function forget(layoutId) {
    stacks.delete(layoutId);
  }

  function revertedCount() {
    return reverted;
  }

  return { record, undo, depth, lastKind, forget, revertedCount };
}

module.exports = { createJournal };
