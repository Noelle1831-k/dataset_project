"use strict";

const store = require("./store");

const stack = [];

function reset() {
  stack.length = 0;
}

function depth() {
  return stack.length;
}

function record(kind, snapshot, tid) {
  const snap = snapshot === null ? null : Object.assign({}, snapshot);
  stack.push({ kind: kind, id: tid, snap: snap });
}

function peekKind() {
  if (stack.length === 0) {
    return "";
  }
  return stack[stack.length - 1].kind;
}

function applyEntry(entry) {
  if (entry.kind === "ADD") {
    store.removeById(entry.id);
    return true;
  }
  if (entry.kind === "DEL") {
    return store.restoreTask(entry.snap);
  }
  const idx = store.findIndex(entry.id);
  if (idx < 0) {
    return false;
  }
  return store.replaceAt(idx, entry.snap);
}

function undo(n) {
  const total = stack.length;
  if (n < 1 || n > total) {
    return null;
  }
  let applied = 0;
  while (applied < n) {
    const entry = stack.pop();
    if (!applyEntry(entry)) {
      return null;
    }
    applied += 1;
  }
  return [applied, stack.length];
}

module.exports = {
  stack,
  reset,
  depth,
  record,
  peekKind,
  undo,
};
