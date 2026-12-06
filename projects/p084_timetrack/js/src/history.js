"use strict";

const { MAX_ENTRIES } = require("./store");

const MAX_HISTORY = 4096;

class History {
  constructor() {
    this.records = [];
  }

  size() {
    return this.records.length;
  }

  push(payload) {
    if (this.records.length >= MAX_HISTORY) {
      this.records.shift();
    }
    this.records.push(payload);
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }
}

function record(history, entryId, prevCategory, prevMinutes, hadPrev) {
  history.push({
    entryId,
    prevCategory,
    prevMinutes,
    hadPrev,
  });
}

function undoLast(store, history) {
  const payload = history.pop();
  if (payload === null) {
    return { status: "ERR EMPTY", entryId: null };
  }
  if (payload.hadPrev) {
    if (store.count() >= MAX_ENTRIES && !store.contains(payload.entryId)) {
      return { status: "ERR FULL", entryId: null };
    }
    store.put(payload.entryId, payload.prevCategory, payload.prevMinutes);
    return { status: "OK", entryId: payload.entryId };
  }
  store.remove(payload.entryId);
  return { status: "OK", entryId: payload.entryId };
}

module.exports = { MAX_HISTORY, History, record, undoLast };
