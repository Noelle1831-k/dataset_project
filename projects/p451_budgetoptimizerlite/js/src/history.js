"use strict";

const parser = require("./parser");

function undoRecord(st, rec) {
  if (rec.op === "add") {
    st.remove(rec.eid);
    return true;
  }
  if (rec.op === "del") {
    st.insert(rec.entry.clone());
    return true;
  }
  if (rec.op === "set") {
    const target = st.find(rec.eid);
    if (target === undefined) {
      return false;
    }
    target[rec.field] = rec.old;
    st.seq += 1;
    return true;
  }
  return false;
}

function undo(st, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const [steps, code] = parser.parseCount(tokens[1], parser.MAX_STEPS);
  if (code !== null) {
    return "ERR " + code;
  }
  let applied = 0;
  while (applied < steps) {
    const rec = st.popHistory();
    if (rec === null) {
      break;
    }
    undoRecord(st, rec);
    applied += 1;
  }
  return "OK UNDO " + applied + " " + st.count();
}

function pending(st) {
  return st.history.length;
}

function peekOps(st, limit) {
  const kinds = [];
  for (let i = st.history.length - 1; i >= 0; i -= 1) {
    if (kinds.length >= limit) {
      break;
    }
    const rec = st.history[i];
    kinds.push(rec.op === undefined ? "?" : rec.op);
  }
  return kinds;
}

module.exports = { undo, pending, peekOps };
