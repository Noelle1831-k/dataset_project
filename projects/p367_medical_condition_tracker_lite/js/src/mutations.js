"use strict";

const parser = require("./parser");
const { Condition } = require("./store");

function bad(code) {
  return { ok: false, lines: ["ERR " + code] };
}

function good(lines) {
  return { ok: true, lines };
}

function addCondition(store, history, tokens) {
  if (tokens.length !== 5) {
    return bad("ARGS");
  }
  const name = tokens[1];
  if (!parser.isToken(name)) {
    return bad("NAME");
  }
  const severity = parser.parseStrictInt(tokens[2], parser.SEV_MIN, parser.SEV_MAX);
  const duration = parser.parseStrictInt(tokens[3], parser.DUR_MIN, parser.DUR_MAX);
  if (severity === null || duration === null) {
    return bad("RANGE");
  }
  const symptom = tokens[4];
  if (!parser.isToken(symptom)) {
    return bad("SYMPTOM");
  }
  if (store.nameTaken(name)) {
    return bad("DUP");
  }
  history.record(store, "ADD");
  const cid = store.nextId;
  store.nextId += 1;
  const cond = new Condition(cid, name, severity, duration, symptom);
  store.insert(cond);
  return good(["OK " + cid]);
}

function logEntry(store, history, tokens) {
  if (tokens.length !== 5) {
    return bad("ARGS");
  }
  const cid = parser.parsePositive(tokens[1]);
  if (cid === null) {
    return bad("ID");
  }
  const cond = store.get(cid);
  if (cond === undefined) {
    return bad("ID");
  }
  const severity = parser.parseStrictInt(tokens[2], parser.SEV_MIN, parser.SEV_MAX);
  const duration = parser.parseStrictInt(tokens[3], parser.DUR_MIN, parser.DUR_MAX);
  if (severity === null || duration === null) {
    return bad("RANGE");
  }
  const symptom = tokens[4];
  if (!parser.isToken(symptom)) {
    return bad("SYMPTOM");
  }
  history.record(store, "LOG");
  cond.logs.push([severity, duration, symptom]);
  if (cond.status === "ACTIVE") {
    cond.severity = severity;
    cond.duration = duration;
    cond.symptom = symptom;
  }
  return good(["OK " + cid + " " + cond.logCount()]);
}

function updateCondition(store, history, tokens) {
  if (tokens.length !== 4) {
    return bad("ARGS");
  }
  const cid = parser.parsePositive(tokens[1]);
  if (cid === null) {
    return bad("ID");
  }
  const cond = store.get(cid);
  if (cond === undefined) {
    return bad("ID");
  }
  const severity = parser.parseStrictInt(tokens[2], parser.SEV_MIN, parser.SEV_MAX);
  const duration = parser.parseStrictInt(tokens[3], parser.DUR_MIN, parser.DUR_MAX);
  if (severity === null || duration === null) {
    return bad("RANGE");
  }
  history.record(store, "UPDATE");
  cond.severity = severity;
  cond.duration = duration;
  if (cond.severity > parser.SEV_MAX) {
    cond.severity = parser.SEV_MAX;
  }
  return good(["OK " + cid]);
}

function resolveCondition(store, history, tokens) {
  if (tokens.length !== 2) {
    return bad("ARGS");
  }
  const cid = parser.parsePositive(tokens[1]);
  if (cid === null) {
    return bad("ID");
  }
  const cond = store.get(cid);
  if (cond === undefined) {
    return bad("ID");
  }
  history.record(store, "RESOLVE");
  if (cond.status !== "RESOLVED") {
    cond.status = "RESOLVED";
  }
  return good(["OK " + cid]);
}

function deleteCondition(store, history, tokens) {
  if (tokens.length !== 2) {
    return bad("ARGS");
  }
  const cid = parser.parsePositive(tokens[1]);
  if (cid === null) {
    return bad("ID");
  }
  const cond = store.get(cid);
  if (cond === undefined) {
    return bad("ID");
  }
  history.record(store, "DEL");
  store.remove(cid);
  return good(["OK " + cid]);
}

module.exports = {
  addCondition,
  logEntry,
  updateCondition,
  resolveCondition,
  deleteCondition
};
