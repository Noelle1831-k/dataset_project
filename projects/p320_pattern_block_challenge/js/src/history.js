'use strict';

const store = require('./store');

const ACTION_ADD = 1;
const ACTION_PLACE = 2;
const ACTION_REMOVE = 3;

function recordAction(state, kind, before) {
  state.history.push({ kind, before: store.clonePiece(before) });
}

function undoPlace(state, before) {
  const piece = state.pieces.get(before.id);
  if (piece === undefined) {
    return false;
  }
  store.clearPiece(state, piece);
  piece.x = before.x;
  piece.y = before.y;
  piece.rot = before.rot;
  piece.placed = before.placed;
  if (piece.placed) {
    store.markPiece(state, piece);
  }
  return true;
}

function undoRemove(state, before) {
  const restored = store.clonePiece(before);
  state.pieces.set(restored.id, restored);
  if (restored.placed) {
    store.markPiece(state, restored);
  }
  return true;
}

function undoOne(state) {
  if (state.history.length === 0) {
    return false;
  }
  const action = state.history.pop();
  if (action.kind === ACTION_ADD) {
    const piece = state.pieces.get(action.before.id);
    if (piece === undefined) {
      return false;
    }
    store.clearPiece(state, piece);
    state.pieces.delete(action.before.id);
    return true;
  }
  if (action.kind === ACTION_PLACE) {
    return undoPlace(state, action.before);
  }
  if (action.kind === ACTION_REMOVE) {
    return undoRemove(state, action.before);
  }
  return false;
}

function undoMany(state, count) {
  let done = 0;
  let target = count;
  if (target > state.history.length) {
    target = state.history.length;
  }
  while (done < target) {
    if (!undoOne(state)) {
      break;
    }
    done += 1;
  }
  return done;
}

module.exports = {
  ACTION_ADD,
  ACTION_PLACE,
  ACTION_REMOVE,
  recordAction,
  undoOne,
  undoMany,
};
