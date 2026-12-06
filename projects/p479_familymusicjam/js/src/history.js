"use strict";

const parser = require("./parser");

const MAX_UNDO = 64;

class History {
  constructor() {
    this.records = [];
  }

  push(record) {
    this.records.push(record);
    if (this.records.length > MAX_UNDO) {
      this.records.shift();
    }
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }

  size() {
    return this.records.length;
  }
}

function applyInverse(store, record) {
  const op = record.op;
  if (op === "ADD") {
    store.remove(record.id);
    return true;
  }
  if (op === "SET") {
    const track = store.get(record.id);
    if (track === null) {
      return false;
    }
    track[record.field] = record.prev;
    return true;
  }
  if (op === "DEL") {
    return store.add(record.track);
  }
  return false;
}

function doUndo(store, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR " + parser.ERR_SYNTAX];
  }
  const record = hist.pop();
  if (record === null) {
    return ["ERR " + parser.ERR_EMPTY];
  }
  applyInverse(store, record);
  return ["OK UNDO"];
}

module.exports = { MAX_UNDO, History, applyInverse, doUndo };
