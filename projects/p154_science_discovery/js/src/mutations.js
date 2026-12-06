"use strict";

const { MAX_EXP, MAX_TRIALS } = require("./store");
const p = require("./parser");
const STATE_CODES = p.STATE_CODES;

function doAddExp(store, hist, parts) {
  if (parts.length !== 5) {
    return ["ERR BAD_ARG"];
  }
  const eid = p.parsePositive(parts[1]);
  if (eid === null) {
    return ["ERR BAD_ARG"];
  }
  if (!p.validField(parts[2])) {
    return ["ERR BAD_ARG"];
  }
  const budget = p.parseNonNegative(parts[3]);
  const difficulty = p.parsePositive(parts[4]);
  if (budget === null || difficulty === null) {
    return ["ERR BAD_ARG"];
  }
  if (budget > 1000000000 || difficulty < 1 || difficulty > 10) {
    return ["ERR RANGE"];
  }
  if (store.expById.has(eid)) {
    return ["ERR DUP_ID"];
  }
  if (store.exps.length >= MAX_EXP) {
    return ["ERR CAPACITY"];
  }
  const err = store.addExp(eid, parts[2], budget, difficulty);
  if (err !== null) {
    return ["ERR " + err];
  }
  hist.push({ kind: "EXP", eid });
  return ["OK EXP " + eid];
}

function doAddTrial(store, hist, parts) {
  if (parts.length !== 5) {
    return ["ERR BAD_ARG"];
  }
  const eid = p.parsePositive(parts[1]);
  const tid = p.parsePositive(parts[2]);
  if (eid === null || tid === null) {
    return ["ERR BAD_ARG"];
  }
  const cost = p.parseNonNegative(parts[3]);
  const score = p.parseNonNegative(parts[4]);
  if (cost === null || score === null) {
    return ["ERR BAD_ARG"];
  }
  if (score > 10000) {
    return ["ERR RANGE"];
  }
  if (!store.expById.has(eid)) {
    return ["ERR NO_EXP"];
  }
  if (store.trialById.has(tid)) {
    return ["ERR DUP_ID"];
  }
  if (store.trials.length >= MAX_TRIALS) {
    return ["ERR CAPACITY"];
  }
  const exp = store.expById.get(eid);
  if (exp.state !== STATE_CODES.OPEN) {
    return ["ERR STATE"];
  }
  if (exp.spent + cost > exp.budget) {
    return ["ERR OVER_BUDGET"];
  }
  const err = store.addTrial(tid, eid, cost, score);
  if (err !== null) {
    return ["ERR " + err];
  }
  hist.push({ kind: "TRIAL", tid });
  const remain = exp.budget - exp.spent;
  return ["OK TRIAL " + tid + " EXP " + eid + " REMAIN " + remain];
}

function doSetState(store, hist, parts) {
  if (parts.length !== 3) {
    return ["ERR BAD_ARG"];
  }
  const eid = p.parsePositive(parts[1]);
  if (eid === null) {
    return ["ERR BAD_ARG"];
  }
  const exp = store.getExp(eid);
  if (exp === null) {
    return ["ERR NO_EXP"];
  }
  const want = p.parseState(parts[2]);
  if (want === null) {
    return ["ERR BAD_ARG"];
  }
  if (exp.state === want) {
    return ["OK STATE " + eid + " " + parts[2]];
  }
  if (exp.state === STATE_CODES.ARCHIVED) {
    return ["ERR STATE"];
  }
  if (want === STATE_CODES.ARCHIVED && exp.state === STATE_CODES.OPEN) {
    return ["ERR STATE"];
  }
  const prev = exp.state;
  exp.state = want;
  hist.push({ kind: "STATE", eid, prev });
  return ["OK STATE " + eid + " " + parts[2]];
}

function doReset(store, hist) {
  store.reset();
  hist.clear();
  return ["OK RESET"];
}

module.exports = { doAddExp, doAddTrial, doSetState, doReset };
