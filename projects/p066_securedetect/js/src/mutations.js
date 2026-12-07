"use strict";

const { Alert } = require("./store");
const {
  STATUS_ACTIVE,
  parseIntToken,
  scoreInRange,
  severityInRange,
  validId,
  validType
} = require("./parser");

function applyAdd(store, history, args) {
  if (args.length !== 5) {
    return ["ERR SYNTAX"];
  }
  const [aid, atype, sevToken, src, scoreToken] = args;
  if (!validId(aid)) {
    return ["ERR ID"];
  }
  if (!validType(atype)) {
    return ["ERR TYPE"];
  }
  const severity = parseIntToken(sevToken);
  if (severity === null) {
    return ["ERR ARG"];
  }
  const score = parseIntToken(scoreToken);
  if (score === null) {
    return ["ERR ARG"];
  }
  if (!severityInRange(severity) || !scoreInRange(score)) {
    return ["ERR RANGE"];
  }
  if (store.contains(aid)) {
    return ["ERR EXISTS"];
  }
  if (store.isFull()) {
    return ["ERR CAPACITY"];
  }
  store.put(new Alert(aid, atype, severity, src, score, STATUS_ACTIVE));
  history.record("ADD", aid, null);
  return ["OK ADD " + aid];
}

function applyUpdate(store, history, args) {
  if (args.length !== 3) {
    return ["ERR SYNTAX"];
  }
  const aid = args[0];
  if (!validId(aid)) {
    return ["ERR ID"];
  }
  if (!store.contains(aid)) {
    return ["ERR MISSING"];
  }
  const severity = parseIntToken(args[1]);
  const score = parseIntToken(args[2]);
  if (severity === null || score === null) {
    return ["ERR ARG"];
  }
  if (!severityInRange(severity) || !scoreInRange(score)) {
    return ["ERR RANGE"];
  }
  const alert = store.get(aid);
  const previous = [alert.severity, alert.score];
  alert.severity = severity;
  alert.score = score;
  history.record("UPDATE", aid, previous);
  return ["OK UPDATE " + aid];
}

function applyMitigate(store, history, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const aid = args[0];
  if (!validId(aid)) {
    return ["ERR ID"];
  }
  if (!store.contains(aid)) {
    return ["ERR MISSING"];
  }
  const alert = store.get(aid);
  if (alert.status !== STATUS_ACTIVE) {
    return ["ERR ALREADY"];
  }
  alert.status = "MITIGATED";
  history.record("MITIGATE", aid, null);
  return ["OK MITIGATE " + aid];
}

function applyDelete(store, history, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const aid = args[0];
  if (!validId(aid)) {
    return ["ERR ID"];
  }
  if (!store.contains(aid)) {
    return ["ERR MISSING"];
  }
  const removed = store.remove(aid);
  history.record("DEL", aid, removed);
  return ["OK DEL " + aid];
}

module.exports = { applyAdd, applyUpdate, applyMitigate, applyDelete };
