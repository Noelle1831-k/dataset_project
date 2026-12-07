'use strict';

const parser = require('./parser');
const store = require('./store');
const history = require('./history');

function restoreBoard(state, piece) {
  if (piece.placed) {
    store.markPiece(state, piece);
  }
}

function handleAdd(state, id, shape, size) {
  if (!state.initialized) {
    return parser.commandError('STATE');
  }
  if (!parser.validId(id)) {
    return parser.commandError('ID');
  }
  if (!parser.validShape(shape)) {
    return parser.commandError('SHAPE');
  }
  if (size === null || size < 1 || size > 5) {
    return parser.commandError('RANGE');
  }
  if (state.pieces.has(id)) {
    return parser.commandError('EXISTS');
  }
  if (state.pieces.size >= store.MAX_PIECES) {
    return parser.commandError('CAP');
  }
  const piece = store.createPiece(id, shape, size);
  history.recordAction(state, history.ACTION_ADD, piece);
  state.pieces.set(id, piece);
  return 'OK ADD ' + id;
}

function handlePlace(state, id, x, y, rot) {
  if (!state.initialized) {
    return parser.commandError('STATE');
  }
  const piece = state.pieces.get(id);
  if (piece === undefined) {
    return parser.commandError('NOT_FOUND');
  }
  if (rot === null || rot < 0 || rot > 3) {
    return parser.commandError('RANGE');
  }
  const before = store.clonePiece(piece);
  const oldX = piece.x;
  const oldY = piece.y;
  const oldRot = piece.rot;
  const oldPlaced = piece.placed;
  if (oldPlaced) {
    store.clearPiece(state, piece);
  }
  const cells = store.pieceCells(piece, x, y, rot);
  let inside = true;
  for (const cell of cells) {
    if (cell[0] < 0 || cell[1] < 0 ||
        cell[0] >= state.width || cell[1] >= state.height) {
      inside = false;
      break;
    }
  }
  if (!inside) {
    piece.x = oldX;
    piece.y = oldY;
    piece.rot = oldRot;
    piece.placed = oldPlaced;
    restoreBoard(state, piece);
    return parser.commandError('BOUNDS');
  }
  if (!store.cellsFit(state, cells)) {
    piece.x = oldX;
    piece.y = oldY;
    piece.rot = oldRot;
    piece.placed = oldPlaced;
    restoreBoard(state, piece);
    return parser.commandError('OVERLAP');
  }
  piece.x = x;
  piece.y = y;
  piece.rot = rot;
  piece.placed = true;
  history.recordAction(state, history.ACTION_PLACE, before);
  store.markPiece(state, piece);
  return 'OK PLACE ' + id + ' ' + x + ' ' + y + ' ' + rot + ' ' + cells.length;
}

function handleRemove(state, id) {
  if (!state.initialized) {
    return parser.commandError('STATE');
  }
  const piece = state.pieces.get(id);
  if (piece === undefined) {
    return parser.commandError('NOT_FOUND');
  }
  const before = store.clonePiece(piece);
  store.clearPiece(state, piece);
  history.recordAction(state, history.ACTION_REMOVE, before);
  state.pieces.delete(id);
  return 'OK REMOVE ' + id;
}

module.exports = { handleAdd, handlePlace, handleRemove };
