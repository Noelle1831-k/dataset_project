class HistoryEntry {
  constructor(action, targetId, snapshot) {
    this.action = action;
    this.targetId = targetId;
    this.snapshot = snapshot;
  }
}

function push(history, store, action, targetId) {
  history.push(new HistoryEntry(action, targetId, store.snapshot()));
}

function undo(history, store) {
  if (!canUndo(history)) {
    return "ERR EMPTY";
  }
  const entry = history.pop();
  store.restore(entry.snapshot);
  return "OK UNDO " + entry.action + " " + String(entry.targetId);
}

function depth(history) {
  return history.length;
}

function canUndo(history) {
  return history.length > 0;
}

function latest(history) {
  if (history.length === 0) {
    return null;
  }
  return history[history.length - 1];
}

function clear(history) {
  history.length = 0;
}

module.exports = { HistoryEntry, push, undo, depth, canUndo, latest, clear };
