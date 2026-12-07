"use strict";
// Undo stack holding inverse actions for every successful mutation.

const { Expense } = require("./store");

function recordAdd(hist, eid) {
  hist.push({ kind: "ADD", eid });
}

function recordUpdate(hist, eid, oldAmount) {
  hist.push({ kind: "UPD", eid, oldAmount });
}

function recordDelete(hist, exp) {
  hist.push({ kind: "DEL", rec: exp.clone() });
}

function recordBudget(hist, cat, previous) {
  if (previous === null || previous === undefined) {
    hist.push({ kind: "BUDGET", cat, had: false, prev: 0 });
  } else {
    hist.push({ kind: "BUDGET", cat, had: true, prev: previous });
  }
}

function undo(store, hist) {
  if (hist.length === 0) {
    return ["ERR UNDO"];
  }
  const action = hist.pop();
  const kind = action.kind;
  if (kind === "ADD") {
    store.drop(action.eid);
  } else if (kind === "UPD") {
    const exp = store.get(action.eid);
    if (exp !== null) {
      exp.amount = action.oldAmount;
    }
  } else if (kind === "DEL") {
    const rec = action.rec;
    store.put(new Expense(rec.eid, rec.cat, rec.amount, rec.day));
  } else {
    if (action.had) {
      store.setBudget(action.cat, action.prev);
    } else {
      store.dropBudget(action.cat);
    }
  }
  return ["OK UNDO " + kind];
}

function depth(hist) {
  return hist.length;
}

module.exports = { recordAdd, recordUpdate, recordDelete, recordBudget, undo, depth };
