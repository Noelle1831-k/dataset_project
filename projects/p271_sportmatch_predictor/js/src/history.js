"use strict";

const LABELS = {
  TEAM_NEW: "TEAM",
  TEAM_UPDATE: "TEAM",
  FIXTURE: "FIXTURE",
  PREDICT: "PREDICT",
  EVAL: "EVAL"
};

class History {
  constructor() {
    this.stack = [];
    this.log = [];
    this.counter = 0;
  }

  record(kind, key, payload) {
    this.counter += 1;
    this.stack.push({ kind: kind, key: key, payload: payload });
    this.log.push({ seq: this.counter, kind: kind, key: key });
  }

  depth() {
    return this.stack.length;
  }

  undo(store) {
    if (this.stack.length === 0) {
      return null;
    }
    const entry = this.stack.pop();
    const kind = entry.kind;
    const key = entry.key;
    if (kind === "TEAM_NEW") {
      if (Object.prototype.hasOwnProperty.call(store.teams, key)) {
        delete store.teams[key];
      }
    } else if (kind === "TEAM_UPDATE") {
      store.teams[key] = entry.payload;
    } else if (kind === "FIXTURE") {
      if (Object.prototype.hasOwnProperty.call(store.fixtures, key)) {
        delete store.fixtures[key];
      }
    } else if (kind === "PREDICT") {
      store.clearPrediction(key);
    } else if (kind === "EVAL") {
      store.clearEvaluation(key);
    }
    const label = Object.prototype.hasOwnProperty.call(LABELS, kind) ? LABELS[kind] : kind;
    return [label, key];
  }

  recent(limit) {
    if (limit <= 0) {
      return [];
    }
    let start = this.log.length - limit;
    if (start < 0) {
      start = 0;
    }
    const out = [];
    let idx = start;
    while (idx < this.log.length) {
      out.push(this.log[idx]);
      idx += 1;
    }
    return out;
  }
}

function historyLines(hist, limit) {
  const rows = hist.recent(limit);
  const lines = ["HISTORY " + rows.length];
  for (const row of rows) {
    const label = Object.prototype.hasOwnProperty.call(LABELS, row.kind) ? LABELS[row.kind] : row.kind;
    lines.push("H " + row.seq + " " + label + " " + row.key);
  }
  return lines;
}

module.exports = { LABELS, History, historyLines };
