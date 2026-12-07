"use strict";

const parser = require("./parser");

function cmdAdd(store, hist, args) {
  if (args.length < 3) {
    return ["ERR MISSING_ARG"];
  }
  if (args.length > 3) {
    return ["ERR BAD_ARG"];
  }
  const fid = args[0];
  const size = parser.parseSize(args[1]);
  const path = args[2];
  if (!parser.validId(fid)) {
    return ["ERR BAD_ARG"];
  }
  if (size === null) {
    return ["ERR BAD_ARG"];
  }
  if (!parser.validPath(path)) {
    return ["ERR BAD_ARG"];
  }
  if (store.has(fid)) {
    return ["ERR DUP_ID"];
  }
  if (store.isFull()) {
    return ["ERR FULL"];
  }
  if (!store.insert(fid, size, path)) {
    return ["ERR FULL"];
  }
  hist.record("ADD", fid, size, path);
  return ["OK ADD " + fid + " " + size];
}

function cmdUpdate(store, hist, args) {
  if (args.length < 2) {
    return ["ERR MISSING_ARG"];
  }
  if (args.length > 2) {
    return ["ERR BAD_ARG"];
  }
  const fid = args[0];
  const size = parser.parseSize(args[1]);
  if (!parser.validId(fid) || size === null) {
    return ["ERR BAD_ARG"];
  }
  const previous = store.updateSize(fid, size);
  if (previous === null) {
    return ["ERR NO_ID"];
  }
  const record = store.get(fid);
  hist.record("UPDATE", fid, previous, record.path);
  return ["OK UPDATE " + fid + " " + size];
}

function cmdDel(store, hist, args) {
  if (args.length < 1) {
    return ["ERR MISSING_ARG"];
  }
  if (args.length > 1) {
    return ["ERR BAD_ARG"];
  }
  const fid = args[0];
  if (!parser.validId(fid)) {
    return ["ERR BAD_ARG"];
  }
  const record = store.remove(fid);
  if (record === null) {
    return ["ERR NO_ID"];
  }
  hist.record("DEL", fid, record.size, record.path);
  return ["OK DEL " + fid + " " + record.size];
}

function cmdCap(store, hist, args) {
  if (args.length < 1) {
    return ["ERR MISSING_ARG"];
  }
  if (args.length > 1) {
    return ["ERR BAD_ARG"];
  }
  const capacity = parser.parseCount(args[0]);
  if (capacity === null) {
    return ["ERR BAD_ARG"];
  }
  store.setCapacity(capacity);
  return ["OK CAP " + capacity];
}

function cmdUndo(store, hist, args) {
  let steps = 1;
  if (args.length > 1) {
    return ["ERR BAD_ARG"];
  }
  if (args.length === 1) {
    const value = parser.parseInteger(args[0]);
    if (value === null || value < 1) {
      return ["ERR BAD_ARG"];
    }
    steps = value;
  }
  if (!hist.canUndo(steps) || steps === 0) {
    return ["ERR EMPTY_HISTORY"];
  }
  const lines = hist.undo(store, steps);
  if (lines === null) {
    return ["ERR EMPTY_HISTORY"];
  }
  return ["OK UNDO " + steps].concat(lines);
}

module.exports = { cmdAdd, cmdUpdate, cmdDel, cmdCap, cmdUndo };
