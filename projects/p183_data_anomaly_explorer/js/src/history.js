"use strict";

const { removePoint, overwriteValue, insertPoint } = require("./store");

function newHistory() {
  return [];
}

function record(hist, entry) {
  hist.push(entry);
}

function undo(store, hist) {
  if (hist.length === 0) {
    return null;
  }
  const entry = hist.pop();
  if (entry.kind === "ADD") {
    const removed = removePoint(store, entry.id);
    if (removed === null) {
      hist.push(entry);
      return null;
    }
    return entry.id;
  }
  if (entry.kind === "UPD") {
    const previous = overwriteValue(store, entry.id, entry.old);
    if (previous === null) {
      hist.push(entry);
      return null;
    }
    return entry.id;
  }
  if (entry.kind === "DEL") {
    const restored = insertPoint(store, entry.id, entry.metric, entry.value);
    if (!restored) {
      hist.push(entry);
      return null;
    }
    return entry.id;
  }
  hist.push(entry);
  return null;
}

module.exports = { newHistory, record, undo };
