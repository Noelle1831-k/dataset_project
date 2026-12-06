"use strict";

const store = require("./store");

const MAX_HISTORY = 1024;

function newHistory() {
  return [];
}

function depth(hist) {
  return hist.length;
}

function record(hist, delta) {
  if (hist.length >= MAX_HISTORY) {
    hist.shift();
  }
  hist.push(delta);
  return delta;
}

function undo(st, hist) {
  if (hist.length === 0) {
    return "ERR UNDO_EMPTY";
  }
  const delta = hist.pop();
  const kind = delta.kind;
  if (kind === "EMP") {
    store.deleteEmp(st, delta.id);
  } else if (kind === "TASK") {
    store.deleteTask(st, delta.id);
  } else if (kind === "ASSIGN" || kind === "MOVE") {
    const task = store.findTask(st, delta.id);
    if (task !== null) {
      task.emp = delta.prevEmp;
    }
  } else if (kind === "PROG") {
    const task = store.findTask(st, delta.id);
    if (task !== null) {
      task.pct = delta.prevPct;
    }
  }
  return "OK UNDO " + kind;
}

function peekKind(hist) {
  if (hist.length === 0) {
    return null;
  }
  return hist[hist.length - 1].kind;
}

module.exports = { MAX_HISTORY, newHistory, depth, record, undo, peekKind };
