"use strict";

const { parseIntToken } = require("./parser");

class HistoryRecord {
  constructor(id, before) {
    this.id = id;
    this.before = before === null ? null : before.copy();
  }
}

class History {
  constructor() {
    this.records = [];
  }

  record(id, before) {
    this.records.push(new HistoryRecord(id, before));
  }

  size() {
    return this.records.length;
  }

  pop() {
    return this.records.length > 0 ? this.records.pop() : null;
  }
}

function rollback(vault, history, tokens) {
  if (tokens.length > 2) {
    return "ERR SYNTAX";
  }
  let requested = 1;
  if (tokens.length === 2) {
    requested = parseIntToken(tokens[1], 1, 1000000);
    if (requested === null) {
      return "ERR ARG";
    }
  }
  let applied = 0;
  while (applied < requested) {
    const record = history.pop();
    if (record === null) {
      break;
    }
    if (record.before === null) {
      vault.remove(record.id);
    } else {
      vault.put(record.before.copy());
    }
    applied += 1;
  }
  if (applied === 0) {
    return "ERR NO_HISTORY";
  }
  return `OK UNDO ${applied}`;
}

module.exports = { History, HistoryRecord, rollback };
