"use strict";

const parser = require("./parser");
const store = require("./store");

function describeRoll(rec) {
  return "QUERY " + rec.id + " DICE=" + rec.dice.join(",") + " TOTAL=" + rec.total +
    " SCORE=" + rec.score + " KIND=" + rec.kind;
}

function runLog(st, wanted) {
  const total = st.actions.length;
  let start = total - wanted;
  if (start < 0) {
    start = 0;
  }
  const lines = [];
  let idx = start;
  while (idx < total) {
    const item = st.actions[idx];
    lines.push("LOG " + item.seq + " " + item.label + " " + item.detail);
    idx += 1;
  }
  lines.push("OK LOG n=" + (total - start));
  return lines.join("\n");
}

function runQuery(st, toks) {
  if (!st.ready) {
    return parser.fail("E_STATE");
  }
  if (toks.length < 2 || toks.length > 3) {
    return parser.fail("E_ARGS");
  }
  if (toks.length === 3) {
    if (toks[1] !== "LOG") {
      return parser.fail("E_ARGS");
    }
    const wanted = parser.parseInteger(toks[2]);
    if (wanted === null) {
      return parser.fail("E_ARGS");
    }
    if (wanted < 1 || wanted > 64) {
      return parser.fail("E_RANGE");
    }
    return runLog(st, wanted);
  }
  const rid = parser.parseInteger(toks[1]);
  if (rid === null) {
    return parser.fail("E_ARGS");
  }
  if (rid < 1) {
    return parser.fail("E_RANGE");
  }
  const idx = store.findRoll(st, rid);
  if (idx < 0) {
    return parser.fail("E_NOTFOUND");
  }
  return describeRoll(st.rolls[idx]);
}

module.exports = { describeRoll, runLog, runQuery };
