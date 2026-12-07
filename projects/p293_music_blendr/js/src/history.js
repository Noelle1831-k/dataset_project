"use strict";

const { parseInteger } = require("./parser");

const HISTORY_LIMIT = 64;
const UNDO_MAX = 32;

class History {
  constructor(limit) {
    this.limit = limit === undefined ? HISTORY_LIMIT : limit;
    this.records = [];
  }

  size() {
    return this.records.length;
  }

  push(record) {
    if (this.records.length >= this.limit) {
      this.records.shift();
    }
    this.records.push(record);
  }

  recordAdd(track) {
    this.push({ kind: "add", track: track.copy() });
  }

  recordRemove(track) {
    this.push({ kind: "remove", track: track.copy() });
  }

  recordSet(track, field, oldValue) {
    this.push({
      kind: "set",
      track: track.copy(),
      field: field,
      old: oldValue,
    });
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }
}

function invert(store, record) {
  if (record.kind === "add") {
    store.remove(record.track.id);
    return;
  }
  if (record.kind === "remove") {
    store.put(record.track.copy());
    return;
  }
  let track = store.get(record.track.id);
  if (track === null) {
    store.put(record.track.copy());
    track = store.get(record.track.id);
  }
  track.setField(record.field, record.old);
}

function undo(store, history, steps) {
  if (steps < 1 || steps > UNDO_MAX) {
    return ["ERR RANGE", 0];
  }
  if (history.size() < steps) {
    return ["ERR NOHIST", 0];
  }
  let done = 0;
  while (done < steps) {
    const record = history.pop();
    if (record === null) {
      break;
    }
    invert(store, record);
    done += 1;
  }
  return [null, done];
}

function parseSteps(args) {
  if (args.length === 0) {
    return 1;
  }
  if (args.length !== 1) {
    return null;
  }
  return parseInteger(args[0]);
}

module.exports = { HISTORY_LIMIT, UNDO_MAX, History, invert, undo, parseSteps };
