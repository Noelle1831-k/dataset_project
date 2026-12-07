"use strict";

// Bounded undo stack.
const MAX_HISTORY = 4096;

function newHistory() {
  return [];
}

function push(stack, action) {
  stack.push(action);
  if (stack.length > MAX_HISTORY) {
    const overflow = stack.length - MAX_HISTORY;
    stack.splice(0, overflow);
  }
}

function depth(stack) {
  return stack.length;
}

function isEmpty(stack) {
  return stack.length === 0;
}

function pop(stack) {
  if (stack.length === 0) {
    return null;
  }
  return stack.pop();
}

function undoLast(stack, applier) {
  const action = pop(stack);
  if (action === null) {
    return 0;
  }
  if (!applier(action)) {
    return 0;
  }
  return 1;
}

function snapshot(stack, limit) {
  if (limit <= 0) {
    return [];
  }
  let start = stack.length - limit;
  if (start < 0) {
    start = 0;
  }
  const out = [];
  let i = start;
  while (i < stack.length) {
    out.push(stack[i]);
    i += 1;
  }
  return out;
}

function clear(stack) {
  stack.length = 0;
  return 0;
}

module.exports = {
  MAX_HISTORY,
  newHistory,
  push,
  depth,
  isEmpty,
  pop,
  undoLast,
  snapshot,
  clear,
};
