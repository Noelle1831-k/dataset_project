"use strict";

const store = require("./store");
const stack = [];

function clear() {
  stack.length = 0;
}

function record(operation, itemId) {
  stack.push({
    op: operation,
    id: itemId,
    items: store.cloneItems(),
  });
  return stack.length;
}

function depth() {
  return stack.length;
}

function undo() {
  if (stack.length === 0) {
    return ["ERR NOTHING"];
  }
  const entry = stack.pop();
  store.replaceAll(entry.items);
  return ["OK UNDO " + entry.op + "|" + entry.id];
}

function lastEntry() {
  if (stack.length === 0) {
    return null;
  }
  return stack[stack.length - 1];
}

module.exports = { clear, record, depth, undo, lastEntry };
