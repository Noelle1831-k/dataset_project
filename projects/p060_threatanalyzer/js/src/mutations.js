"use strict";

const parser = require("./parser");
const { makeThreat } = require("./store");

function add(store, history, args) {
  if (!parser.exactArgs(args, 4)) {
    return "ERR ARGS";
  }
  const [threatId, severityText, confidenceText, source] = args;
  if (!parser.validId(threatId)) {
    return "ERR ID";
  }
  const severity = parser.parseIntStrict(severityText, 1, 5);
  if (severity === null) {
    return "ERR SEV_RANGE";
  }
  const confidence = parser.parseIntStrict(confidenceText, 0, 10000);
  if (confidence === null) {
    return "ERR CONF_RANGE";
  }
  if (store.find(threatId) !== undefined) {
    return "ERR DUP_ID";
  }
  if (store.full()) {
    return "ERR CAPACITY";
  }
  const record = makeThreat(threatId, severity, confidence, source);
  store.insert(record);
  history.record("ADD", record);
  return "OK ADD " + threatId;
}

function update(store, history, args) {
  if (!parser.exactArgs(args, 3)) {
    return "ERR ARGS";
  }
  const [threatId, severityText, confidenceText] = args;
  const severity = parser.parseIntStrict(severityText, 1, 5);
  if (severity === null) {
    return "ERR SEV_RANGE";
  }
  const confidence = parser.parseIntStrict(confidenceText, 0, 10000);
  if (confidence === null) {
    return "ERR CONF_RANGE";
  }
  const record = store.find(threatId);
  if (record === undefined) {
    return "ERR NOT_FOUND";
  }
  history.record("UPDATE", record);
  record.severity = severity;
  record.confidence = confidence;
  return "OK UPDATE " + threatId;
}

function triage(store, history, args) {
  if (!parser.exactArgs(args, 2)) {
    return "ERR ARGS";
  }
  const [threatId, statusText] = args;
  const status = parser.parseStatus(statusText);
  if (status < 0) {
    return "ERR STATUS";
  }
  const record = store.find(threatId);
  if (record === undefined) {
    return "ERR NOT_FOUND";
  }
  if (record.status === status) {
    return "ERR SAME_STATE";
  }
  history.record("TRIAGE", record);
  record.status = status;
  return "OK TRIAGE " + threatId + " " + statusText;
}

function remove(store, history, args) {
  if (!parser.exactArgs(args, 1)) {
    return "ERR ARGS";
  }
  const threatId = args[0];
  const record = store.find(threatId);
  if (record === undefined) {
    return "ERR NOT_FOUND";
  }
  history.record("REMOVE", record);
  store.remove(threatId);
  return "OK REMOVE " + threatId;
}

function undo(store, history, args) {
  if (!parser.exactArgs(args, 0)) {
    return "ERR ARGS";
  }
  if (history.empty()) {
    return "ERR EMPTY_HISTORY";
  }
  const threatId = history.undo(store);
  if (!threatId) {
    return "ERR CAPACITY";
  }
  return "OK UNDO " + threatId;
}

function dispatch(store, history, command, args) {
  if (command === "ADD") {
    return add(store, history, args);
  }
  if (command === "UPDATE") {
    return update(store, history, args);
  }
  if (command === "TRIAGE") {
    return triage(store, history, args);
  }
  if (command === "REMOVE") {
    return remove(store, history, args);
  }
  if (command === "UNDO") {
    return undo(store, history, args);
  }
  return null;
}

module.exports = { add, update, triage, remove, undo, dispatch };
