"use strict";

const store = require("./store");

const MAX_HISTORY = 1000;

function record(state, kind, exId, snapshot) {
  if (!Array.isArray(state.history)) {
    state.history = [];
  }
  if (state.history.length >= MAX_HISTORY) {
    state.history.shift();
  }
  state.history.push({ kind: kind, id: exId, snap: snapshot });
}

function depth(state) {
  if (!Array.isArray(state.history)) {
    return 0;
  }
  return state.history.length;
}

function undo(state) {
  if (!Array.isArray(state.history) || state.history.length === 0) {
    return null;
  }
  const action = state.history.pop();
  const kind = action.kind;
  const exId = action.id;
  const snap = action.snap;
  if (kind === "ADD") {
    store.deleteExercise(state, exId);
  } else if (kind === "REMOVE") {
    if (snap !== null && state.exercises.length < store.MAX_EXERCISES) {
      state.exercises.push(store.clone(snap));
    }
  } else {
    const target = store.lookup(state, exId);
    if (target !== null && snap !== null) {
      store.restore(target, snap);
    }
  }
  return { kind: kind, id: exId };
}

function peekKind(state) {
  if (!Array.isArray(state.history) || state.history.length === 0) {
    return null;
  }
  return state.history[state.history.length - 1].kind;
}

module.exports = { MAX_HISTORY, record, depth, undo, peekKind };
