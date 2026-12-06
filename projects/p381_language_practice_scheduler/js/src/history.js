"use strict";

const { rebuildSession } = require("./store");
const MAX_HISTORY = 256;

class History {
  constructor() {
    this.records = [];
  }

  push(record) {
    if (record === null || record === undefined) {
      return;
    }
    this.records.push(record);
    while (this.records.length > MAX_HISTORY) {
      this.records.shift();
    }
  }

  size() {
    return this.records.length;
  }

  pop() {
    if (this.records.length === 0) {
      return null;
    }
    return this.records.pop();
  }

  revertLog(store, record) {
    const session = store.get(record.sid);
    if (session === undefined) {
      return null;
    }
    session.logged -= record.delta;
    if (session.logged < 0) {
      session.logged = 0;
    }
    return record.sid;
  }

  revertUpd(store, record) {
    const session = store.get(record.sid);
    if (session === undefined) {
      return null;
    }
    session.minutes = record.minutes;
    session.priority = record.priority;
    return record.sid;
  }

  revert(store, record) {
    if (record.op === "ADD") {
      store.drop(record.sid);
      return record.sid;
    }
    if (record.op === "LOG") {
      return this.revertLog(store, record);
    }
    if (record.op === "UPD") {
      return this.revertUpd(store, record);
    }
    store.put(rebuildSession(record.session));
    return record.sid;
  }

  undo(store) {
    const record = this.pop();
    if (record === null) {
      return "ERR NO_UNDO";
    }
    const restored = this.revert(store, record);
    if (restored === null) {
      return "ERR NOTFOUND";
    }
    return "OK UNDO " + restored;
  }
}

module.exports = { MAX_HISTORY, History };
