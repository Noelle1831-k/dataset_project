"use strict";

const parser = require("./parser");

const MAX_HISTORY = 4096;

class History {
  constructor() {
    this.entries = [];
  }

  size() {
    return this.entries.length;
  }

  push(entry) {
    if (this.entries.length >= MAX_HISTORY) {
      this.entries.shift();
    }
    this.entries.push(entry);
    return entry;
  }

  pop() {
    if (this.entries.length === 0) {
      return null;
    }
    return this.entries.pop();
  }

  clear() {
    this.entries = [];
  }
}

function undoOnce(store, history) {
  const entry = history.pop();
  if (entry === null) {
    return null;
  }
  const dataset = store.find(entry.ds);
  if (dataset === null) {
    return { field: "missing", rid: entry.ds };
  }
  if (entry.kind === "add") {
    const index = store.rowIndex(dataset, entry.rid);
    if (index >= 0) {
      store.removeAt(dataset, index);
    }
    dataset.nextId = entry.prevNextId;
    return { field: "add", rid: entry.rid };
  }
  if (entry.kind === "del") {
    store.insertAt(dataset, entry.record, entry.pos);
    return { field: "del", rid: entry.rid };
  }
  const index = store.rowIndex(dataset, entry.rid);
  if (index >= 0) {
    const record = dataset.records[index];
    if (entry.field === "name") {
      record.name = entry.old;
    } else if (entry.field === "group") {
      record.group = entry.old;
    } else {
      record.value = entry.old;
    }
  }
  return { field: entry.field, rid: entry.rid };
}

function doUndo(store, tokens, history) {
  if (tokens.length !== 1 && tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  let count = 1;
  if (tokens.length === 2) {
    count = parser.parseUint(tokens[1]);
    if (count === null || count === 0) {
      return "ERR BAD_ARG";
    }
  }
  if (history.size() === 0) {
    return "ERR NO_HISTORY";
  }
  const lines = [];
  let done = 0;
  while (done < count) {
    const result = undoOnce(store, history);
    if (result === null) {
      break;
    }
    if (result.field === "missing") {
      continue;
    }
    lines.push("UNDO " + String(result.rid) + " " + result.field);
    done += 1;
  }
  lines.unshift("OK UNDO " + String(done));
  return lines.join("\n");
}

module.exports = { MAX_HISTORY, History, undoOnce, doUndo };
