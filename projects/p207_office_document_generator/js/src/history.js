"use strict";

function createHistory() {
  return { items: [] };
}

function push(history, label, snapshot) {
  history.items.push({ label: label, snapshot: snapshot });
}

function undo(history) {
  if (history.items.length === 0) {
    return null;
  }
  return history.items.pop();
}

function depth(history) {
  return history.items.length;
}

function isEmpty(history) {
  return history.items.length === 0;
}

function clear(history) {
  history.items = [];
}

function lastLabel(history) {
  if (history.items.length === 0) {
    return null;
  }
  return history.items[history.items.length - 1].label;
}

function labels(history) {
  return history.items.map((entry) => entry.label);
}

function replay(state, snapshot) {
  state.docs = snapshot.docs;
  state.order = snapshot.order;
  return state;
}

function truncate(history, keep) {
  let limit = keep;
  if (limit < 0) {
    limit = 0;
  }
  while (history.items.length > limit) {
    history.items.pop();
  }
  return depth(history);
}

module.exports = { createHistory, push, undo, depth, isEmpty, clear,
  lastLabel, labels, replay, truncate };
