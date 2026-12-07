"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function cmdSuite(st, hist, toks) {
  if (toks.length !== 3) {
    return ["ERR ARG"];
  }
  const sid = toks[1];
  if (!parser.validId(sid)) {
    return ["ERR ARG"];
  }
  const budget = parser.parseUint(toks[2]);
  if (budget === null) {
    return ["ERR ARG"];
  }
  if (budget > 1000000) {
    return ["ERR RANGE"];
  }
  const failure = store.addSuite(st, sid, budget);
  if (failure !== null) {
    return ["ERR " + failure];
  }
  history.push(hist, { op: "SUITE", sid });
  return ["OK SUITE " + sid];
}

function cmdCase(st, hist, toks) {
  if (toks.length !== 5) {
    return ["ERR ARG"];
  }
  const cid = toks[1];
  const sid = toks[2];
  if (!parser.validId(cid) || !parser.validId(sid)) {
    return ["ERR ARG"];
  }
  const priority = parser.parseUint(toks[3]);
  const duration = parser.parseUint(toks[4]);
  if (priority === null || duration === null) {
    return ["ERR ARG"];
  }
  if (priority < 1 || priority > 5) {
    return ["ERR RANGE"];
  }
  if (duration < 1 || duration > store.DURATION_MAX) {
    return ["ERR RANGE"];
  }
  if (!store.hasSuite(st, sid)) {
    return ["ERR NO_SUITE"];
  }
  const holder = store.makeCase(cid, sid, priority, duration);
  const failure = store.addCase(st, holder);
  if (failure !== null) {
    return ["ERR " + failure];
  }
  history.push(hist, { op: "CASE", case: store.cloneCase(holder) });
  return ["OK CASE " + cid];
}

function cmdUpdate(st, hist, toks) {
  if (toks.length !== 4) {
    return ["ERR ARG"];
  }
  const cid = toks[1];
  if (!parser.validId(cid)) {
    return ["ERR ARG"];
  }
  const priority = parser.parseUint(toks[2]);
  const duration = parser.parseUint(toks[3]);
  if (priority === null || duration === null) {
    return ["ERR ARG"];
  }
  if (priority < 1 || priority > 5) {
    return ["ERR RANGE"];
  }
  if (duration < 1 || duration > store.DURATION_MAX) {
    return ["ERR RANGE"];
  }
  const holder = st.cases.get(cid);
  if (holder === undefined) {
    return ["ERR NO_CASE"];
  }
  history.push(hist, { op: "UPDATE", case: store.cloneCase(holder) });
  holder.priority = priority;
  holder.duration = duration;
  return ["OK UPDATE " + cid];
}

function cmdDel(st, hist, toks) {
  if (toks.length !== 2) {
    return ["ERR ARG"];
  }
  const cid = toks[1];
  if (!parser.validId(cid)) {
    return ["ERR ARG"];
  }
  const holder = st.cases.get(cid);
  if (holder === undefined) {
    return ["ERR NO_CASE"];
  }
  history.push(hist, { op: "DEL", case: store.cloneCase(holder) });
  st.cases.delete(cid);
  return ["OK DEL " + cid];
}

module.exports = { cmdSuite, cmdCase, cmdUpdate, cmdDel };
