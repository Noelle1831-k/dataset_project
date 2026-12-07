"use strict";

const { cloneRecord } = require("./domain");

// Per-record LIFO snapshot stacks for exact rewind replay.
function createJournal() {
  const stacks = new Map();

  function record(recordId, snapshot) {
    if (!stacks.has(recordId)) {
      stacks.set(recordId, []);
    }
    const stack = stacks.get(recordId);
    stack.push(snapshot === null || snapshot === undefined ? null : cloneRecord(snapshot));
  }

  function depth(recordId) {
    const stack = stacks.get(recordId);
    return stack === undefined ? 0 : stack.length;
  }

  function consume(recordId, steps) {
    const stack = stacks.get(recordId);
    if (stack === undefined || steps < 1 || stack.length < steps) {
      return null;
    }
    const taken = [];
    for (let index = 0; index < steps; index += 1) {
      taken.push(stack.pop());
    }
    return taken;
  }

  function snapshotDepthTotal() {
    let total = 0;
    for (const stack of stacks.values()) {
      total += stack.length;
    }
    return total;
  }

  return { record, depth, consume, snapshotDepthTotal };
}

module.exports = { createJournal };
