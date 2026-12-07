"use strict";

const MAX_HISTORY = 40;

function capture(store) {
  const records = [];
  for (const asset of store.ordered()) {
    records.push(asset.clone());
  }
  return records;
}

function push(stack, snapshot) {
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push(snapshot);
  return stack.length;
}

function canUndo(stack) {
  return stack.length > 0;
}

function undo(store, stack) {
  if (!canUndo(stack)) {
    return [false, "ERR NO_UNDO"];
  }
  const records = stack.pop();
  store.restore(records);
  return [true, `OK UNDO ${store.count()}`];
}

function depth(stack) {
  return stack.length;
}

module.exports = { MAX_HISTORY, capture, push, canUndo, undo, depth };
