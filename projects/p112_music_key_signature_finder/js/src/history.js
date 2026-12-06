"use strict";

function record(history, action, ident, notes) {
  const saved = notes === null ? null : notes.slice();
  history.push({ action, id: ident, notes: saved });
}

function undo(history, store) {
  if (history.length === 0) {
    return null;
  }
  const entry = history.pop();
  const action = entry.action;
  const ident = entry.id;
  const saved = entry.notes;
  if (action === "ADD") {
    store.remove(ident);
  } else if (action === "UPDATE") {
    store.update(ident, saved);
  } else if (action === "DELETE") {
    store.insert(ident, saved);
  } else {
    return null;
  }
  return [action, ident];
}

function depth(history) {
  return history.length;
}

function clear(history) {
  history.length = 0;
}

module.exports = { record, undo, depth, clear };
