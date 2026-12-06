"use strict";

const p = require("./parser");
const { STATE_NAMES } = require("./store");

function doListExp(store, parts) {
  if (parts.length > 2) {
    return ["ERR BAD_ARG"];
  }
  let want = null;
  if (parts.length === 2) {
    if (!p.validField(parts[1])) {
      return ["ERR BAD_ARG"];
    }
    want = parts[1];
  }
  const rows = [];
  const live = store.liveExps();
  for (let i = 0; i < live.length; i += 1) {
    const e = live[i];
    if (want === null || e.field === want) {
      rows.push(e);
    }
  }
  rows.sort((a, b) => a.eid - b.eid);
  const out = [];
  for (const e of rows) {
    out.push(
      "EXP " + e.eid + " " + e.field + " " + e.budget + " " + e.spent + " " +
      e.difficulty + " " + STATE_NAMES[e.state] + " " + e.trialCount
    );
  }
  out.push("END " + rows.length);
  return out;
}

function fieldOf(store, eid) {
  const e = store.getExp(eid);
  if (e === null) {
    return null;
  }
  return e.field;
}

function collectFieldSums(store) {
  const sums = new Map();
  const live = store.liveExps();
  for (const e of live) {
    const prev = sums.get(e.field);
    if (prev === undefined) {
      sums.set(e.field, e.yieldSum);
    } else {
      sums.set(e.field, prev + e.yieldSum);
    }
  }
  return sums;
}

module.exports = { doListExp, fieldOf, collectFieldSums };
