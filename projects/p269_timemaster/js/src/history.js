"use strict";

const store = require("./store");

const STACK_LIMIT = 200;

function push(stack, state, label) {
  stack.push({ label: label, saved: store.snapshot(state) });
  while (stack.length > STACK_LIMIT) {
    stack.shift();
  }
}

function depth(stack) {
  return stack.length;
}

function undo(state, stack) {
  if (stack.length === 0) {
    return ["ERR UNDO_EMPTY"];
  }
  const entry = stack.pop();
  store.restore(state, entry.saved);
  return ["OK UNDO " + entry.label];
}

function clear(stack) {
  while (stack.length > 0) {
    stack.pop();
  }
}

function peekLabel(stack) {
  if (stack.length === 0) {
    return "-";
  }
  return stack[stack.length - 1].label;
}

module.exports = { push, depth, undo, clear, peekLabel };
