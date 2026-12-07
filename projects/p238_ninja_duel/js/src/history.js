const st = require("./store");

function createHistory() {
  return { stack: [] };
}

function record(hist, store) {
  if (hist.stack.length >= st.HISTORY_DEPTH) {
    hist.stack.shift();
  }
  hist.stack.push(st.snapshot(store));
}

function undo(store, hist) {
  if (hist.stack.length === 0) {
    return false;
  }
  const snap = hist.stack.pop();
  st.restore(store, snap);
  return true;
}

function depth(hist) {
  return hist.stack.length;
}

function clear(hist) {
  hist.stack = [];
}

function handleUndo(store, hist) {
  if (!undo(store, hist)) {
    return "ERR UNDO_EMPTY";
  }
  return "OK UNDO " + depth(hist);
}

module.exports = { createHistory, record, undo, depth, clear, handleUndo };
