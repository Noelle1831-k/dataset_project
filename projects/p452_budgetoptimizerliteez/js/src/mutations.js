"use strict";

const {
  parseInteger,
  parseKind,
  validCat,
  validId,
  validAmount,
  validDay,
  validLimit,
} = require("./parser");
const { MAX_ITEMS, MAX_GOALS, makeEntry, copyEntry } = require("./store");
const { pushHistory } = require("./history");

function handleAdd(store, tokens) {
  if (tokens.length !== 6) {
    return ["ERR SYNTAX"];
  }
  const eid = parseInteger(tokens[1]);
  if (!validId(eid)) {
    return eid !== null ? ["ERR BAD_ID"] : ["ERR SYNTAX"];
  }
  const kind = parseKind(tokens[2]);
  if (kind === null) {
    return ["ERR BAD_KIND"];
  }
  const cat = tokens[3];
  if (!validCat(cat)) {
    return ["ERR BAD_CAT"];
  }
  const cents = parseInteger(tokens[4]);
  if (!validAmount(cents)) {
    return cents !== null ? ["ERR BAD_AMOUNT"] : ["ERR SYNTAX"];
  }
  const day = parseInteger(tokens[5]);
  if (!validDay(day)) {
    return day !== null ? ["ERR BAD_DAY"] : ["ERR SYNTAX"];
  }
  if (store.find(eid) !== null) {
    return ["ERR ID_EXISTS"];
  }
  if (store.items.length >= MAX_ITEMS) {
    return ["ERR CAPACITY"];
  }
  if (!pushHistory(store, ["del", eid])) {
    return ["ERR CAPACITY"];
  }
  store.add(makeEntry(eid, kind, cat, cents, day));
  return ["OK ADD " + String(eid) + " " + String(store.items.length)];
}

function handleUpd(store, tokens) {
  if (tokens.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const eid = parseInteger(tokens[1]);
  if (!validId(eid)) {
    return eid !== null ? ["ERR BAD_ID"] : ["ERR SYNTAX"];
  }
  const cents = parseInteger(tokens[2]);
  if (!validAmount(cents)) {
    return cents !== null ? ["ERR BAD_AMOUNT"] : ["ERR SYNTAX"];
  }
  const day = parseInteger(tokens[3]);
  if (!validDay(day)) {
    return day !== null ? ["ERR BAD_DAY"] : ["ERR SYNTAX"];
  }
  const entry = store.find(eid);
  if (entry === null) {
    return ["ERR ID_MISSING"];
  }
  if (!pushHistory(store, ["upd", eid, entry.cents, entry.day])) {
    return ["ERR CAPACITY"];
  }
  entry.cents = cents;
  entry.day = day;
  return ["OK UPD " + String(eid) + " " + String(store.items.length)];
}

function handleDel(store, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const eid = parseInteger(tokens[1]);
  if (!validId(eid)) {
    return eid !== null ? ["ERR BAD_ID"] : ["ERR SYNTAX"];
  }
  const entry = store.find(eid);
  if (entry === null) {
    return ["ERR ID_MISSING"];
  }
  if (!pushHistory(store, ["add", copyEntry(entry)])) {
    return ["ERR CAPACITY"];
  }
  store.remove(eid);
  return ["OK DEL " + String(eid) + " " + String(store.items.length)];
}

function handleGoal(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const cat = tokens[1];
  if (!validCat(cat)) {
    return ["ERR BAD_CAT"];
  }
  const limit = parseInteger(tokens[2]);
  if (!validLimit(limit)) {
    return limit !== null ? ["ERR BAD_LIMIT"] : ["ERR SYNTAX"];
  }
  const previous = store.goalLimit(cat);
  if (previous === null && store.goals.size >= MAX_GOALS) {
    return ["ERR CAPACITY"];
  }
  if (!pushHistory(store, ["goal", cat, previous])) {
    return ["ERR CAPACITY"];
  }
  store.setGoal(cat, limit);
  return ["OK GOAL " + cat + " " + String(limit) + " " + String(store.goals.size)];
}

module.exports = { handleAdd, handleUpd, handleDel, handleGoal };
