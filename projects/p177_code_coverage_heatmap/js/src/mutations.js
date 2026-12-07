"use strict";

const store = require("./store");
const history = require("./history");
const parser = require("./parser");

function handleAdd(db, journal, args) {
  if (!parser.expectArgs(args, 4, 4)) {
    return ["ERR SYNTAX"];
  }
  const fileId = args[0];
  const module = args[1];
  if (!parser.validName(fileId) || !parser.validName(module)) {
    return ["ERR ARG"];
  }
  const total = store.parsePositive(args[2]);
  if (total < 0) {
    return ["ERR ARG"];
  }
  const covered = store.parseBounded(args[3], 0, total);
  if (covered < 0) {
    return ["ERR ARG"];
  }
  if (db.find(fileId) !== null) {
    return ["ERR DOMAIN"];
  }
  const rec = store.makeRecord(fileId, module, total, covered);
  db.insert(rec);
  history.pushEntry(journal, "ADD", fileId, null);
  return ["OK ADD " + fileId + " " + String(store.coverageBp(total, covered))];
}

function handleUpd(db, journal, args) {
  if (!parser.expectArgs(args, 2, 2)) {
    return ["ERR SYNTAX"];
  }
  const fileId = args[0];
  if (!parser.validName(fileId)) {
    return ["ERR ARG"];
  }
  const rec = db.find(fileId);
  if (rec === null) {
    return ["ERR DOMAIN"];
  }
  const covered = store.parseBounded(args[1], 0, rec.total);
  if (covered < 0) {
    return ["ERR ARG"];
  }
  history.pushEntry(journal, "UPD", fileId, store.snapshot(rec));
  rec.covered = covered;
  return ["OK UPD " + fileId + " " + String(store.coverageBp(rec.total, covered))];
}

function handleDel(db, journal, args) {
  if (!parser.expectArgs(args, 1, 1)) {
    return ["ERR SYNTAX"];
  }
  const fileId = args[0];
  if (!parser.validName(fileId)) {
    return ["ERR ARG"];
  }
  const rec = db.remove(fileId);
  if (rec === null) {
    return ["ERR DOMAIN"];
  }
  history.pushEntry(journal, "DEL", fileId, store.snapshot(rec));
  return ["OK DEL " + fileId];
}

module.exports = { handleAdd, handleUpd, handleDel };
