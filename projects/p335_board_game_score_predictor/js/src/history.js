"use strict";

const storeApi = require("./store");

function newHistory() {
  return { entries: [] };
}

function clearHistory(history) {
  history.entries = [];
  return history;
}

function pushAdd(history, pid) {
  history.entries.push({ kind: "ADD", pid: pid, snap: null });
}

function pushRecord(history, pid, snapshot) {
  history.entries.push({ kind: "RECORD", pid: pid, snap: Object.assign({}, snapshot) });
}

function historyDepth(history) {
  return history.entries.length;
}

function peekEntry(history) {
  if (history.entries.length === 0) {
    return null;
  }
  return history.entries[history.entries.length - 1];
}

function dropEntry(history) {
  if (history.entries.length === 0) {
    return null;
  }
  return history.entries.pop();
}

function undoAdd(store, pid) {
  return storeApi.removePlayer(store, pid);
}

function undoRecord(store, pid, snapshot) {
  const index = storeApi.findIndex(store, pid);
  if (index < 0) {
    return false;
  }
  storeApi.restorePlayer(store, index, snapshot);
  return true;
}

function performUndo(store, history) {
  const entry = peekEntry(history);
  if (entry === null) {
    return { status: "ERR", kind: "EMPTY_HISTORY", pid: 0 };
  }
  if (!store.initialized) {
    return { status: "ERR", kind: "NO_INIT", pid: 0 };
  }
  dropEntry(history);
  const pid = entry.pid;
  if (entry.kind === "ADD") {
    if (!undoAdd(store, pid)) {
      return { status: "ERR", kind: "NO_PLAYER", pid: pid };
    }
    return { status: "OK", kind: "ADD", pid: pid };
  }
  if (storeApi.findPlayer(store, pid) === null) {
    return { status: "ERR", kind: "NO_PLAYER", pid: pid };
  }
  if (!undoRecord(store, pid, entry.snap)) {
    return { status: "ERR", kind: "NO_PLAYER", pid: pid };
  }
  return { status: "OK", kind: "RECORD", pid: pid };
}

module.exports = {
  newHistory,
  clearHistory,
  pushAdd,
  pushRecord,
  historyDepth,
  peekEntry,
  dropEntry,
  undoAdd,
  undoRecord,
  performUndo,
};
