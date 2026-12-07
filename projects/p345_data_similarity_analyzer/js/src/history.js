"use strict";

const { MAX_HISTORY } = require("./parser");
const { replaceFromHistory } = require("./mutations");

class UndoRecord {
  constructor(kind, dsId, existed, tokens) {
    this.kind = kind;
    this.dsId = dsId;
    this.existed = existed;
    this.tokens = tokens;
  }
}

class History {
  constructor() {
    this.records = [];
  }

  record(kind, dsId, existed, tokens) {
    this.records.push(new UndoRecord(kind, dsId, existed, tokens.slice()));
    if (this.records.length > MAX_HISTORY) {
      this.records.shift();
    }
  }

  size() {
    return this.records.length;
  }

  undo(store) {
    if (this.records.length === 0) {
      return ["ERR NOTHING"];
    }
    const record = this.records.pop();
    const restored = replaceFromHistory(store, record.dsId, record.existed, record.tokens);
    if (!restored) {
      return ["ERR CAP"];
    }
    return ["UNDO " + record.kind];
  }
}

module.exports = { UndoRecord, History };
