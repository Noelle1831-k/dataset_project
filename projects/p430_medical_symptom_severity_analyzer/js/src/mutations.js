"use strict";

const parser = require("./parser");

function createRecord(store, sym, day, severity, duration) {
  if (!parser.isSym(sym)) {
    return { action: null, err: "SYM" };
  }
  if (!parser.validDay(day)) {
    return { action: null, err: "ARG" };
  }
  if (!parser.validSeverity(severity) || !parser.validDuration(duration)) {
    return { action: null, err: "ARG" };
  }
  if (store.findPair(sym, day) !== null) {
    return { action: null, err: "DUP" };
  }
  const rec = store.add(sym, day, severity, duration);
  return { action: { kind: "LOG", rec }, err: null };
}

function updateRecord(store, recordId, severity, duration) {
  if (recordId === null || recordId <= 0) {
    return { action: null, err: "ARG" };
  }
  if (!parser.validSeverity(severity) || !parser.validDuration(duration)) {
    return { action: null, err: "ARG" };
  }
  const old = store.findId(recordId);
  if (old === null) {
    return { action: null, err: "NOTFOUND" };
  }
  const snapshot = Object.assign({}, old);
  old.severity = severity;
  old.duration = duration;
  return { action: { kind: "UPDATE", rec: snapshot }, err: null };
}

function deleteRecord(store, recordId) {
  if (recordId === null || recordId <= 0) {
    return { action: null, err: "ARG" };
  }
  const old = store.findId(recordId);
  if (old === null) {
    return { action: null, err: "NOTFOUND" };
  }
  const snapshot = Object.assign({}, old);
  store.removeId(recordId);
  return { action: { kind: "DELETE", rec: snapshot }, err: null };
}

module.exports = { createRecord, updateRecord, deleteRecord };
