"use strict";

// Bounded snapshot stack used for multi-step rollback.

const { cloneTrip } = require("./store");

const MAX_HIST = 64;

function histPush(store, label) {
  const snapshot = {
    label: label,
    trips: store.trips.map((trip) => cloneTrip(trip)),
  };
  if (store.stack.length >= MAX_HIST) {
    store.stack.shift();
  }
  store.stack.push(snapshot);
  return true;
}

function histDepth(store) {
  return store.stack.length;
}

function histLabels(store) {
  return store.stack.map((snapshot) => snapshot.label);
}

function histUndo(store, steps) {
  if (steps < 1) {
    return "UNDO";
  }
  if (steps > store.stack.length) {
    return "UNDO";
  }
  let snapshot = null;
  for (let i = 0; i < steps; i += 1) {
    snapshot = store.stack.pop();
  }
  store.trips = snapshot.trips.map((trip) => cloneTrip(trip));
  return null;
}

function histClear(store) {
  store.stack = [];
  return 0;
}

module.exports = { MAX_HIST, histPush, histDepth, histLabels, histUndo, histClear };
