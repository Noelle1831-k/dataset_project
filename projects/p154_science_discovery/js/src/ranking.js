"use strict";

const p = require("./parser");

function rankCompare(a, b) {
  if (a.yieldSum !== b.yieldSum) {
    return b.yieldSum - a.yieldSum;
  }
  if (a.trialCount !== b.trialCount) {
    return b.trialCount - a.trialCount;
  }
  return a.eid - b.eid;
}

function doTopExp(store, parts) {
  if (parts.length !== 2) {
    return ["ERR BAD_ARG"];
  }
  const k = p.parsePositive(parts[1]);
  if (k === null) {
    return ["ERR BAD_ARG"];
  }
  const eligible = store.liveExps().filter((e) => e.trialCount > 0);
  eligible.sort(rankCompare);
  let limit = k;
  if (limit > eligible.length) {
    limit = eligible.length;
  }
  const out = [];
  let pos = 1;
  while (pos <= limit) {
    const e = eligible[pos - 1];
    out.push("RANK " + pos + " " + e.eid + " " + e.yieldSum + " " + e.trialCount);
    pos += 1;
  }
  out.push("END " + limit);
  return out;
}

module.exports = { rankCompare, doTopExp };
