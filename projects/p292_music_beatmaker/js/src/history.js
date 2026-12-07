const {
  MAX_HISTORY, dropHit, findHit, putHit,
} = require("./store");

function pushUndo(state, kind, hitId, old) {
  if (state.history.length >= MAX_HISTORY) {
    state.history.shift();
  }
  state.history.push({ kind, id: hitId, old: old ? { ...old } : null });
  return state.history.length;
}

function historyDepth(state) {
  return state.history.length;
}

function undoLast(state) {
  if (state.history.length === 0) {
    return null;
  }
  const record = state.history.pop();
  if (record.kind === "ADD") {
    dropHit(state, record.id);
  } else if (record.kind === "SET") {
    if (record.old) {
      state.hits.set(record.id, { ...record.old });
    }
  } else if (record.kind === "DEL") {
    if (record.old && !findHit(state, record.id)) {
      putHit(state, { ...record.old });
    }
  }
  return record;
}

function clearHistory(state) {
  state.history = [];
  return 0;
}

module.exports = { pushUndo, historyDepth, undoLast, clearHistory };
