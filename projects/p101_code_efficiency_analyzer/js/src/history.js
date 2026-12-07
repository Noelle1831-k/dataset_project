"use strict";

const MAX_HISTORY = 4096;
const KIND_ADD = "add";
const KIND_UPDATE = "update";
const KIND_DEL = "del";

class Entry {
  constructor(kind, rid, field, oldValue, record) {
    this.kind = kind;
    this.rid = rid;
    this.field = field === undefined ? null : field;
    this.oldValue = oldValue === undefined ? 0 : oldValue;
    this.record = record === undefined ? null : record;
  }
}

class History {
  constructor() {
    this.entries = [];
  }

  depth() {
    return this.entries.length;
  }

  push(entry) {
    if (this.entries.length >= MAX_HISTORY) {
      return false;
    }
    this.entries.push(entry);
    return true;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }
}

function recordAdd(rid) {
  return new Entry(KIND_ADD, rid);
}

function recordUpdate(rid, field, oldValue) {
  return new Entry(KIND_UPDATE, rid, field, oldValue);
}

function recordDelete(record) {
  return new Entry(KIND_DEL, record.rid, null, 0, record.copy());
}

module.exports = {
  MAX_HISTORY,
  KIND_ADD,
  KIND_UPDATE,
  KIND_DEL,
  Entry,
  History,
  recordAdd,
  recordUpdate,
  recordDelete,
};
