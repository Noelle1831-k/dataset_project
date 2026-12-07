"use strict";

const parser = require("./parser");
const store = require("./store");

function doAdd(state, hist, fields) {
  if (fields.length !== 5) {
    return ["ERR ARG"];
  }
  const pid = parser.parseInteger(fields[1], 1, 999999);
  if (pid === null) {
    return ["ERR ARG"];
  }
  if (!parser.validIdent(fields[2]) || !parser.validIdent(fields[3]) || !parser.validIdent(fields[4])) {
    return ["ERR ARG"];
  }
  const err = store.addError(state, pid);
  if (err !== null) {
    return [err];
  }
  hist.snapshot(state, "ADD");
  store.addPlayer(state, pid, fields[2], fields[3], fields[4]);
  return ["OK ADD " + pid];
}

function doRecord(state, hist, fields) {
  if (fields.length !== 6) {
    return ["ERR ARG"];
  }
  const pid = parser.parseInteger(fields[1], 1, 999999);
  const mid = parser.parseInteger(fields[2], 1, 999999);
  const points = parser.parseInteger(fields[3], 0, 100000);
  const minutes = parser.parseInteger(fields[4], 0, 100000);
  const assists = parser.parseInteger(fields[5], 0, 100000);
  if (pid === null || mid === null) {
    return ["ERR ARG"];
  }
  if (points === null || minutes === null || assists === null) {
    return ["ERR ARG"];
  }
  const err = store.recordError(state, pid, mid);
  if (err !== null) {
    return [err];
  }
  hist.snapshot(state, "RECORD");
  store.putRecord(state, pid, mid, points, minutes, assists);
  return ["OK RECORD " + pid + " " + mid + " " + points];
}

function doDel(state, hist, fields) {
  if (fields.length !== 2) {
    return ["ERR ARG"];
  }
  const pid = parser.parseInteger(fields[1], 1, 999999);
  if (pid === null) {
    return ["ERR ARG"];
  }
  if (store.findPlayer(state, pid) === null) {
    return ["ERR NO_ID"];
  }
  hist.snapshot(state, "DEL");
  store.removePlayer(state, pid);
  return ["OK DEL " + pid];
}

module.exports = { doAdd, doRecord, doDel };
