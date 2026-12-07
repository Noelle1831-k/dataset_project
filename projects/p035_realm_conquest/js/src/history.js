function historyDepth(store) {
  if (!store.active) {
    return 0;
  }
  let depth = store.history.length;
  if (depth > 999) {
    depth = 999;
  }
  return depth;
}

function canUndo(store) {
  if (!store.active) {
    return false;
  }
  return store.history.length > 0;
}

function undo(store, args) {
  if (!store.active) {
    return "ERR UNINIT";
  }
  if (args.length !== 0) {
    return "ERR ARG";
  }
  const depth = historyDepth(store);
  if (depth < 1) {
    return "ERR UNDO_EMPTY";
  }
  const restored = store.restore();
  if (!restored) {
    return "ERR UNDO_EMPTY";
  }
  return "OK UNDO " + store.turn;
}

module.exports = { undo, historyDepth, canUndo };
