"use strict";

const HISTORY_CAP = 32;

class History {
  constructor() {
    this.entries = [];
  }

  push(record) {
    this.entries.push(record);
    while (this.entries.length > HISTORY_CAP) {
      this.entries.shift();
    }
  }

  size() {
    return this.entries.length;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  describe() {
    if (this.entries.length === 0) {
      return "OK HIST 0 -";
    }
    const parts = [];
    for (let index = this.entries.length - 1; index >= 0; index -= 1) {
      const entry = this.entries[index];
      parts.push(entry.kind + ":" + entry.rid);
    }
    return "OK HIST " + String(this.entries.length) + " " + parts.join(",");
  }
}

function replay(state, record) {
  const kind = record.kind;
  const rid = record.rid;
  if (kind === "ADD") {
    state.drop(rid);
    return "OK UNDO ADD " + rid;
  }
  if (kind === "UPD") {
    const route = state.get(rid);
    if (route === null) {
      return "ERR NOENT";
    }
    route.applyMetrics(record.prev[0], record.prev[1], record.prev[2]);
    state.invalidate();
    return "OK UNDO UPD " + rid;
  }
  if (kind === "DEL") {
    if (record.route === null) {
      return "ERR NOENT";
    }
    state.put(record.route.clone());
    return "OK UNDO DEL " + rid;
  }
  return "ERR CMD";
}

function undo(state) {
  const record = state.history.pop();
  if (record === null) {
    return "ERR EMPTY";
  }
  return replay(state, record);
}

module.exports = { History, replay, undo, HISTORY_CAP };
