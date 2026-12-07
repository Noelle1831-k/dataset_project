"use strict";

const parser = require("./parser");
const storeMod = require("./store");
const history = require("./history");

const ERR = parser.ERR;

function handleCreate(store, hist, toks) {
  if (toks.length !== 3) {
    return ERR.SYNTAX;
  }
  const dsId = toks[1];
  const name = toks[2];
  if (!parser.validName(dsId) || !parser.validName(name)) {
    return ERR.ARG;
  }
  if (store.get(dsId) !== null) {
    return ERR.EXISTS;
  }
  if (store.atLimit()) {
    return ERR.LIMIT;
  }
  store.create(dsId, name);
  hist.push(history.makeRecord(history.CREATE, dsId));
  return "OK " + dsId;
}

function handleAdd(store, hist, toks) {
  if (toks.length !== 4) {
    return ERR.SYNTAX;
  }
  const dsId = toks[1];
  const item = store.get(dsId);
  if (item === null) {
    return ERR.NO_DS;
  }
  const x = parser.parseCoord(toks[2]);
  const y = parser.parseCoord(toks[3]);
  if (x === null || y === null) {
    return ERR.ARG;
  }
  if (item.size() >= storeMod.MAX_POINTS) {
    return ERR.FULL;
  }
  item.append(x, y);
  hist.push(history.makeRecord(history.ADD, dsId));
  return "OK " + item.size();
}

function handleDel(store, hist, toks) {
  if (toks.length !== 3) {
    return ERR.SYNTAX;
  }
  const dsId = toks[1];
  const item = store.get(dsId);
  if (item === null) {
    return ERR.NO_DS;
  }
  const idx = parser.parsePositive(toks[2], 1, storeMod.MAX_POINTS);
  if (idx === null) {
    return ERR.ARG;
  }
  if (idx > item.size()) {
    return ERR.RANGE;
  }
  const removed = item.removeAt(idx - 1);
  hist.push(history.makeRecord(history.DEL, dsId, idx - 1, removed.x, removed.y));
  return "OK " + item.size();
}

function handleUndo(store, hist, toks) {
  if (toks.length !== 1) {
    return ERR.SYNTAX;
  }
  const record = hist.pop();
  if (record === null) {
    return ERR.EMPTY;
  }
  return history.applyUndo(store, record);
}

module.exports = { handleCreate, handleAdd, handleDel, handleUndo };
