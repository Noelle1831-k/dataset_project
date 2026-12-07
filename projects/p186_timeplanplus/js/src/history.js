'use strict';

const { UNDO_LIMIT, cloneState, restoreState } = require('./store');

function trimStack(stack) {
  let overflow = stack.length - UNDO_LIMIT;
  while (overflow > 0) {
    stack.shift();
    overflow -= 1;
  }
}

function pushSnapshot(state) {
  state.undo.push(cloneState(state));
  trimStack(state.undo);
}

function undoDepth(state) {
  return state.undo.length;
}

function redoDepth(state) {
  return state.redo.length;
}

function doUndo(state) {
  if (state.undo.length === 0) {
    return 'ERR NO_UNDO';
  }
  const current = cloneState(state);
  const snapshot = state.undo.pop();
  state.redo.push(current);
  trimStack(state.redo);
  restoreState(state, snapshot);
  return 'OK UNDO ' + state.undo.length + ' ' + state.redo.length;
}

function doRedo(state) {
  if (state.redo.length === 0) {
    return 'ERR NO_REDO';
  }
  const current = cloneState(state);
  const snapshot = state.redo.pop();
  state.undo.push(current);
  trimStack(state.undo);
  restoreState(state, snapshot);
  return 'OK REDO ' + state.undo.length + ' ' + state.redo.length;
}

module.exports = {
  trimStack,
  pushSnapshot,
  undoDepth,
  redoDepth,
  doUndo,
  doRedo,
};
