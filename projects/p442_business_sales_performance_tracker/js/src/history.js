"use strict";

const store = require("./store");

const MAX_HISTORY = 512;

function record(ledger, kind, key, before) {
  const entry = {
    seq: store.nextSeq(ledger),
    kind: kind,
    key: key,
    before: before,
  };
  const stack = ledger.history;
  if (stack.length >= MAX_HISTORY) {
    stack.shift();
  }
  stack.push(entry);
  return entry.seq;
}

function undoLast(ledger) {
  const stack = ledger.history;
  if (stack.length === 0) {
    return null;
  }
  const entry = stack.pop();
  const before = entry.before;
  if (entry.kind === "ADD") {
    store.eraseSale(ledger, entry.key);
  } else if (entry.kind === "UPDATE") {
    const rec = store.lookup(ledger, entry.key);
    if (rec !== null && before !== null) {
      rec.amount = before.amount;
      rec.units = before.units;
    }
  } else if (entry.kind === "DEL") {
    if (before !== null) {
      store.insertSale(ledger, { ...before });
    }
  } else if (entry.kind === "GOAL") {
    if (before === null) {
      store.dropGoal(ledger, entry.key);
    } else {
      store.setGoal(ledger, entry.key, before.target);
    }
  }
  return [entry.kind, entry.key];
}

function recent(ledger, limit) {
  const stack = ledger.history;
  let cap = limit;
  if (cap > stack.length) {
    cap = stack.length;
  }
  const rows = [];
  let idx = stack.length - 1;
  while (rows.length < cap && idx >= 0) {
    const entry = stack[idx];
    rows.push([entry.seq, entry.kind, entry.key]);
    idx -= 1;
  }
  return rows;
}

function depth(ledger) {
  return ledger.history.length;
}

module.exports = { MAX_HISTORY, record, undoLast, recent, depth };
