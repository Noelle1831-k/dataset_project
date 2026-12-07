"use strict";

const { expectArgs, parseInteger, validId, validRole } = require("./parser");
const { ClassRec } = require("./store");
const { handleUndo } = require("./history");

const MAX_CLASSES = 15;

function handleClass(store, history, tokens) {
  const args = expectArgs(tokens, 6);
  if (args === null) { return "ERR SYNTAX"; }
  const ident = args[0];
  const role = args[1];
  if (!validId(ident)) { return "ERR ID"; }
  if (!validRole(role)) { return "ERR ROLE"; }
  const power = parseInteger(args[2], 0, 1000);
  const cost = parseInteger(args[3], 0, 1000);
  const synergy = parseInteger(args[4], 0, 200);
  if (power === null || cost === null || synergy === null) { return "ERR RANGE"; }
  const old = store.get(ident);
  if (old === null) {
    if (store.count() >= MAX_CLASSES) { return "ERR ROSTER_FULL"; }
    const rec = new ClassRec(ident, role, power, cost, synergy);
    store.put(rec);
    history.push("ADD", rec, false);
    return "OK ADD " + ident;
  }
  history.push("UPDATE", old, true);
  store.put(new ClassRec(ident, role, power, cost, synergy));
  return "OK UPDATE " + ident;
}

function handleRemove(store, history, tokens) {
  const args = expectArgs(tokens, 2);
  if (args === null) { return "ERR SYNTAX"; }
  const ident = args[0];
  if (!validId(ident)) { return "ERR ID"; }
  const old = store.get(ident);
  if (old === null) { return "ERR NOT_FOUND"; }
  history.push("REMOVE", old, true);
  store.remove(ident);
  return "OK REMOVE " + ident;
}

function mutate(store, history, tokens) {
  if (tokens[0] === "CLASS") { return handleClass(store, history, tokens); }
  if (tokens[0] === "REMOVE") { return handleRemove(store, history, tokens); }
  if (tokens[0] === "UNDO") { return handleUndo(store, history); }
  return null;
}

module.exports = { MAX_CLASSES, handleClass, handleRemove, mutate };
