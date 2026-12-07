"use strict";

const parser = require("./parser");
const history = require("./history");
const { Entity } = require("./store");

function doAdd(store, toks) {
  if (toks.length !== 6) {
    return "E_ARG";
  }
  const eid = toks[1];
  const kindTok = toks[2];
  const cat = toks[3];
  const amountTok = toks[4];
  const dayTok = toks[5];
  if (!parser.validId(eid)) {
    return "E_ID";
  }
  const kind = parser.parseKind(kindTok);
  if (kind === null) {
    return "E_KIND";
  }
  if (!parser.validCategory(cat)) {
    return "E_CAT";
  }
  const amount = parser.parseAmount(amountTok);
  if (amount === null) {
    return "E_AMOUNT";
  }
  const day = parser.parseDay(dayTok);
  if (day === null) {
    return "E_DAY";
  }
  if (store.find(eid) !== undefined) {
    return "E_DUP";
  }
  const ent = new Entity(eid, kind, cat, amount, day);
  if (!store.insert(ent)) {
    return "E_CAP";
  }
  history.pushAdd(store, ent);
  return null;
}

function doUpdate(store, toks) {
  if (toks.length !== 6) {
    return "E_ARG";
  }
  const eid = toks[1];
  if (!parser.validId(eid)) {
    return "E_ID";
  }
  const old = store.find(eid);
  if (old === undefined) {
    return "E_ID";
  }
  const kind = parser.parseKind(toks[2]);
  if (kind === null) {
    return "E_KIND";
  }
  const cat = toks[3];
  if (!parser.validCategory(cat)) {
    return "E_CAT";
  }
  const amount = parser.parseAmount(toks[4]);
  if (amount === null) {
    return "E_AMOUNT";
  }
  const day = parser.parseDay(toks[5]);
  if (day === null) {
    return "E_DAY";
  }
  history.pushUpdate(store, old);
  old.kind = kind;
  old.cat = cat;
  old.amount = amount;
  old.day = day;
  return null;
}

function doDel(store, toks) {
  if (toks.length !== 3) {
    return "E_ARG";
  }
  const eid = toks[1];
  if (!parser.validId(eid)) {
    return "E_ID";
  }
  const ent = store.find(eid);
  if (ent === undefined) {
    return "E_ID";
  }
  history.pushDel(store, ent);
  store.remove(eid);
  return null;
}

function doLimit(store, toks) {
  if (toks.length !== 3) {
    return "E_ARG";
  }
  const cat = toks[1];
  if (!parser.validCategory(cat)) {
    return "E_CAT";
  }
  const cents = parser.parseLimit(toks[2]);
  if (cents === null) {
    return "E_AMOUNT";
  }
  const had = store.limits.has(cat);
  const old = store.limitOf(cat);
  history.pushLimit(store, cat, old, had);
  if (!store.setLimit(cat, cents)) {
    store.history.pop();
    return "E_CAP";
  }
  return null;
}

module.exports = { doAdd, doUpdate, doDel, doLimit };
