"use strict";

const { parseInteger, inValueRange, validIdent, MAX_ID_LEN, MAX_METRIC_LEN } = require("./parser");
const { hasPoint, insertPoint, removePoint, overwriteValue, getPoint } = require("./store");
const { record } = require("./history");

function applyAdd(store, hist, pid, metric, valueToken) {
  if (!validIdent(pid, MAX_ID_LEN) || !validIdent(metric, MAX_METRIC_LEN)) {
    return ["ERR", "ERR ID"];
  }
  const value = parseInteger(valueToken);
  if (value === null || !inValueRange(value)) {
    return ["ERR", "ERR ARG"];
  }
  if (hasPoint(store, pid)) {
    return ["ERR", "ERR DUP"];
  }
  if (!insertPoint(store, pid, metric, value)) {
    return ["ERR", "ERR CAP"];
  }
  record(hist, { kind: "ADD", id: pid });
  return ["OK", pid];
}

function applyUpd(store, hist, pid, valueToken) {
  if (!validIdent(pid, MAX_ID_LEN)) {
    return ["ERR", "ERR ID"];
  }
  const value = parseInteger(valueToken);
  if (value === null || !inValueRange(value)) {
    return ["ERR", "ERR ARG"];
  }
  const item = getPoint(store, pid);
  if (item === undefined) {
    return ["ERR", "ERR NOTFOUND"];
  }
  const oldValue = overwriteValue(store, pid, value);
  record(hist, { kind: "UPD", id: pid, old: oldValue });
  return ["OK", pid];
}

function applyDel(store, hist, pid) {
  if (!validIdent(pid, MAX_ID_LEN)) {
    return ["ERR", "ERR ID"];
  }
  const item = getPoint(store, pid);
  if (item === undefined) {
    return ["ERR", "ERR NOTFOUND"];
  }
  const removed = removePoint(store, pid);
  record(hist, { kind: "DEL", id: pid, metric: removed.metric, value: removed.value });
  return ["OK", pid];
}

module.exports = { applyAdd, applyUpd, applyDel };
