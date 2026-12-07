"use strict";

const store = require("./store");

function doInit(board, hist, stats, rows, cols) {
  if (!store.dimsOk(rows, cols)) {
    return "ERR DIM";
  }
  board.init(rows, cols);
  hist.clear();
  stats.reset();
  return `OK INIT ${rows} ${cols}`;
}

function doSet(board, hist, stats, r, c, value) {
  if (!board.active) {
    return "ERR STATE";
  }
  if (!board.inside(r, c)) {
    return "ERR RANGE";
  }
  if (value < 0 || value > 1) {
    return "ERR VALUE";
  }
  const prev = board.get(r, c);
  board.put(r, c, value);
  hist.recordSet(r, c, prev);
  stats.sets += 1;
  return `OK SET ${r} ${c} ${value}`;
}

function doClick(board, hist, stats, r, c) {
  if (!board.active) {
    return "ERR STATE";
  }
  if (!board.inside(r, c)) {
    return "ERR RANGE";
  }
  board.press(r, c);
  hist.recordClick(r, c);
  stats.presses += 1;
  return `OK CLICK ${r} ${c}`;
}

function doUndo(board, hist, stats) {
  if (!board.active) {
    return "ERR STATE";
  }
  const kind = hist.undo(board);
  if (kind === null) {
    return "ERR EMPTY";
  }
  stats.undos += 1;
  return `OK UNDO ${kind}`;
}

module.exports = { doInit, doSet, doClick, doUndo };
