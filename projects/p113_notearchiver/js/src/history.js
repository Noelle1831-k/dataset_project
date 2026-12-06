"use strict";

// Bounded snapshot history and inverse state replay.

const MAX_HISTORY = 32;

function cloneState(state) {
  const notes = state.notes.map((note) => ({
    id: note.id,
    notebook: note.notebook,
    score: note.score,
    tags: note.tags.slice(),
    archived: note.archived,
  }));
  return { notes };
}

function pushHistory(history, state) {
  if (history.length >= MAX_HISTORY) {
    history.shift();
  }
  history.push(cloneState(state));
}

function undoLast(history, state) {
  if (history.length === 0) {
    return "EMPTY_HISTORY";
  }
  const snapshot = history.pop();
  state.notes = snapshot.notes;
  return null;
}

module.exports = { MAX_HISTORY, cloneState, pushHistory, undoLast };
