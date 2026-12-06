"use strict";

const {
  expectArgc, fail, parseAmount, parseId, parseName, parseRegion, parseUnits,
} = require("./parser");
const { applyInverse } = require("./history");
const { makeRecord } = require("./store");

function applyAdd(store, history, tokens) {
  expectArgc(tokens, 6);
  const rid = parseId(tokens[1]);
  const rep = parseName(tokens[2]);
  const region = parseRegion(tokens[3]);
  const amount = parseAmount(tokens[4]);
  const units = parseUnits(tokens[5]);
  if (store.has(rid)) {
    fail("DUP");
  }
  const rec = makeRecord(rid, rep, region, amount, units);
  store.insert(rec);
  history.record({ op: "ADD", id: rid, rec: store.cloneRecord(rec) });
  return ["OK ADD " + String(rid)];
}

function applyUpdate(store, history, tokens) {
  expectArgc(tokens, 4);
  const rid = parseId(tokens[1]);
  const amount = parseAmount(tokens[2]);
  const units = parseUnits(tokens[3]);
  const rec = store.require(rid);
  const oldAmount = rec.amount;
  const oldUnits = rec.units;
  if (amount === oldAmount && units === oldUnits) {
    history.record({ op: "UPDATE", id: rid, amount: oldAmount, units: oldUnits });
    return ["OK UPDATE " + String(rid)];
  }
  store.replace(rid, amount, units);
  history.record({ op: "UPDATE", id: rid, amount: oldAmount, units: oldUnits });
  return ["OK UPDATE " + String(rid)];
}

function applyDelete(store, history, tokens) {
  expectArgc(tokens, 2);
  const rid = parseId(tokens[1]);
  const rec = store.require(rid);
  const snapshot = store.cloneRecord(rec);
  store.remove(rid);
  history.record({ op: "DEL", id: rid, rec: snapshot });
  return ["OK DEL " + String(rid)];
}

function applyUndo(store, history) {
  const action = history.pop();
  if (action === null) {
    fail("EMPTY");
  }
  const op = applyInverse(store, action);
  if (op === "NONE") {
    fail("EMPTY");
  }
  return ["OK UNDO " + op + " " + String(action.id)];
}

module.exports = { applyAdd, applyUpdate, applyDelete, applyUndo };
