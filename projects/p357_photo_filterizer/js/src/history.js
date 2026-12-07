"use strict";

// Per-image undo stacks: recording snapshots and inverse state replay.

const MAX_HISTORY = 64;

function push(store, image) {
  const stack = store.stack(image.ident);
  if (stack === undefined) {
    return false;
  }
  if (stack.length >= MAX_HISTORY) {
    return false;
  }
  stack.push(image.snapshot());
  return true;
}

function undo(store, image) {
  const stack = store.stack(image.ident);
  if (stack === undefined || stack.length === 0) {
    return null;
  }
  const snap = stack.pop();
  image.restore(snap);
  return stack.length;
}

module.exports = { MAX_HISTORY: MAX_HISTORY, push: push, undo: undo };
