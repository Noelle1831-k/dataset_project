"use strict";

const store = require("./store");

function makeHistory() {
  return [];
}

function trim(hist) {
  while (hist.length > store.MAX_HISTORY) {
    hist.shift();
  }
  return hist.length;
}

function record(hist, label, snap) {
  hist.push({ label, snap });
  return trim(hist);
}

function undo(hist, state) {
  if (hist.length === 0) {
    return { ok: false, lines: ["ERR NO_UNDO"], state };
  }
  const entry = hist.pop();
  const snap = entry.snap;
  const lines = [
    "OK UNDO " + entry.label,
    "STATE events=" + Object.keys(snap.events).length +
      " players=" + Object.keys(snap.players).length +
      " games=" + Object.keys(snap.games).length,
  ];
  return { ok: true, lines, state: snap };
}

function depth(hist) {
  return hist.length;
}

function peekLabel(hist) {
  if (hist.length === 0) {
    return "-";
  }
  return hist[hist.length - 1].label;
}

module.exports = { makeHistory, record, undo, depth, peekLabel, trim };
