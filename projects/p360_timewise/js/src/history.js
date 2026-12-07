// Undo stack recording inverse operations for every mutation.
"use strict";

const store = require("./store");

const HISTORY_LIMIT = 1000;

function new_history() {
  return { stack: [] };
}

function depth(hist) {
  return hist.stack.length;
}

function record(hist, kind, payload) {
  hist.stack.push({ kind: kind, payload: payload });
  while (hist.stack.length > HISTORY_LIMIT) {
    hist.stack.shift();
  }
}

function undo(db, hist) {
  if (hist.stack.length === 0) {
    return "ERR EMPTY";
  }
  const entry = hist.stack.pop();
  const kind = entry.kind;
  const payload = entry.payload;
  const taskId = payload.id;
  if (kind === "ADD") {
    const removed = store.remove_task(db, taskId);
    if (removed === undefined) {
      return "ERR STATE";
    }
    return "OK UNDO ADD " + String(taskId);
  }
  if (kind === "UPDATE") {
    if (!store.replace_task(db, store.clone_task(payload.old))) {
      return "ERR STATE";
    }
    return "OK UNDO UPDATE " + String(taskId);
  }
  if (kind === "DEL") {
    if (!store.insert_task(db, store.clone_task(payload.task))) {
      return "ERR STATE";
    }
    return "OK UNDO DEL " + String(taskId);
  }
  if (kind === "DONE") {
    if (!store.replace_task(db, store.clone_task(payload.old))) {
      return "ERR STATE";
    }
    return "OK UNDO DONE " + String(taskId);
  }
  return "ERR STATE";
}

module.exports = {
  HISTORY_LIMIT: HISTORY_LIMIT,
  new_history: new_history,
  depth: depth,
  record: record,
  undo: undo,
};
