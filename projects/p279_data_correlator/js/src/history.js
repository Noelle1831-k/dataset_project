"use strict";

const UNDO_LIMIT = 256;
const CREATE = "CREATE";
const ADD = "ADD";
const DEL = "DEL";

class History {
  constructor() {
    this.records = [];
  }

  depth() {
    return this.records.length;
  }

  push(record) {
    if (this.records.length >= UNDO_LIMIT) {
      this.records.shift();
    }
    this.records.push(record);
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }
}

function makeRecord(kind, dsId, idx, x, y) {
  const slot = idx === undefined ? 0 : idx;
  const px = x === undefined ? 0 : x;
  const py = y === undefined ? 0 : y;
  return { kind, dsId, idx: slot, x: px, y: py };
}

function applyUndo(store, record) {
  if (record.kind === CREATE) {
    store.drop(record.dsId);
    return "OK CREATE " + record.dsId;
  }
  const item = store.get(record.dsId);
  if (record.kind === ADD) {
    if (item !== null && item.size() > 0) {
      item.removeLast();
    }
    return "OK ADD " + record.dsId;
  }
  if (item !== null && record.idx >= 0 && record.idx <= item.size()) {
    item.insert(record.idx, record.x, record.y);
  }
  return "OK DEL " + record.dsId;
}

module.exports = { UNDO_LIMIT, CREATE, ADD, DEL, History, makeRecord, applyUndo };
