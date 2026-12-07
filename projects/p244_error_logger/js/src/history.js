"use strict";

const parser = require("./parser");
const storeOps = require("./store");

const UNDO_CAP = 64;
const HISTORY_CAP = 500;

class History {
  constructor() {
    this.stack = [];
    this.entries = [];
    this.seq = 0;
  }

  push(action, rid, inverse) {
    this.seq += 1;
    this.entries.push({ seq: this.seq, action: action, id: rid });
    if (this.entries.length > HISTORY_CAP) {
      this.entries = this.entries.slice(-HISTORY_CAP);
    }
    if (inverse === null) {
      return;
    }
    this.stack.push(inverse);
    if (this.stack.length > UNDO_CAP) {
      this.stack = this.stack.slice(-UNDO_CAP);
    }
  }

  depth() {
    return this.stack.length;
  }

  record(store, rid, tag, direction) {
    const rec = store.get(rid);
    if (rec === null) {
      return false;
    }
    if (direction === "add") {
      if (rec.tags.includes(tag)) {
        return true;
      }
      if (rec.tags.length >= storeOps.MAX_TAGS) {
        return false;
      }
      rec.tags.push(tag);
      return true;
    }
    const at = rec.tags.indexOf(tag);
    if (at < 0) {
      return false;
    }
    rec.tags.splice(at, 1);
    return true;
  }
}

function applyInverse(store, inv) {
  const op = inv.op;
  const rid = inv.id;
  if (op === "DEL") {
    store.drop(rid);
    return true;
  }
  if (op === "RESTORE") {
    store.put(inv.rec);
    return true;
  }
  if (op === "FIELDS") {
    const rec = store.get(rid);
    if (rec === null) {
      return false;
    }
    rec.sev = inv.sev;
    rec.ts = inv.ts;
    rec.msg = inv.msg;
    return true;
  }
  if (op === "STATUS") {
    const rec = store.get(rid);
    if (rec === null) {
      return false;
    }
    rec.status = inv.status;
    return true;
  }
  return false;
}

function cmdUndo(store, hist, tokens) {
  if (tokens.length !== 1) {
    return ["ERR ARG"];
  }
  while (hist.stack.length > 0) {
    const inv = hist.stack.pop();
    const op = inv.op;
    const rid = inv.id;
    let ok = false;
    if (op === "RMTAG") {
      ok = hist.record(store, rid, inv.tag, "remove");
    } else if (op === "ADDTAG") {
      ok = hist.record(store, rid, inv.tag, "add");
    } else {
      ok = applyInverse(store, inv);
    }
    if (ok) {
      return ["UNDO " + op + " " + rid];
    }
  }
  return ["ERR EMPTY"];
}

function cmdHistory(store, hist, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARG"];
  }
  const limit = parser.parseIntToken(tokens[1]);
  if (limit === null || limit < 1 || limit > HISTORY_CAP) {
    return ["ERR ARG"];
  }
  const rows = [];
  let index = hist.entries.length - 1;
  while (index >= 0 && rows.length < limit) {
    rows.push(hist.entries[index]);
    index -= 1;
  }
  const lines = ["HIST " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const row = rows[i];
    lines.push(row.seq + " " + row.action + " " + row.id);
  }
  return lines;
}

function cmdDepth(hist) {
  return ["DEPTH " + hist.depth()];
}

module.exports = { UNDO_CAP, HISTORY_CAP, History, applyInverse, cmdUndo, cmdHistory, cmdDepth };
