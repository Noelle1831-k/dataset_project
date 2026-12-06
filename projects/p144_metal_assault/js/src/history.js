"use strict";

const store = require("./store");

const HISTORY_LIMIT = 64;

function makeHistory() {
  return [];
}

function depth(stack) {
  return stack.length;
}

function push(stack, world) {
  const snap = store.snapshot(world);
  stack.push(snap);
  if (stack.length > HISTORY_LIMIT) {
    stack.shift();
  }
}

function pop(stack) {
  if (stack.length === 0) {
    return null;
  }
  return stack.pop();
}

function undo(world, stack) {
  if (stack.length === 0) {
    return "ERR UNDO_EMPTY";
  }
  const snap = stack.pop();
  store.restore(world, snap);
  return "OK UNDO restored=" + stack.length;
}

function clear(stack) {
  while (stack.length > 0) {
    stack.pop();
  }
}

module.exports = { makeHistory, depth, push, pop, undo, clear };
