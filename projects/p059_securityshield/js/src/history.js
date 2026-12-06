"use strict";

const store = require("./store");

function record(state, kind, devId, vulnId, cost) {
  const entries = state.undo;
  if (entries.length >= store.MAX_UNDO) {
    entries.shift();
  }
  entries.push({ kind: kind, id: devId, vid: vulnId, cost: cost });
}

function depth(state) {
  return state.undo.length;
}

function hasEntry(state) {
  return state.undo.length > 0;
}

function applyInverse(state, entry) {
  const kind = entry.kind;
  if (kind === "DEV") {
    store.dropDevice(state, entry.id);
  } else if (kind === "VULN") {
    store.dropVuln(state, entry.vid);
  } else if (kind === "PATCH") {
    const vuln = store.findVuln(state, entry.vid);
    if (vuln !== null) {
      vuln.patched = false;
      state.budget += entry.cost;
    }
  } else if (kind === "ACCESS") {
    store.dropLastAttempt(state, entry.id);
  }
  return kind;
}

function undo(state) {
  if (!hasEntry(state)) {
    return null;
  }
  const entry = state.undo.pop();
  return applyInverse(state, entry);
}

module.exports = { record, depth, hasEntry, applyInverse, undo };
