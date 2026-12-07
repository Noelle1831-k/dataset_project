"use strict";

const parser = require("./parser");
const query = require("./query");

function riskOf(event) {
  const weight = parser.categoryWeight(event.cat);
  return event.score * (100 + weight);
}

function compareRows(a, b) {
  const ra = riskOf(a);
  const rb = riskOf(b);
  if (ra !== rb) {
    return rb - ra;
  }
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.host !== b.host) {
    return a.host < b.host ? -1 : 1;
  }
  return a.eid - b.eid;
}

function cmdRank(store, args) {
  if (args.length !== 2) {
    return ["ERR E_CMD"];
  }
  const k = parser.parseInteger(args[0], 1, parser.K_MAX);
  if (k === null) {
    return ["ERR E_RANGE"];
  }
  const cat = args[1];
  if (cat !== "ALL" && !parser.validCategory(cat)) {
    return ["ERR E_CAT"];
  }
  const rows = query.scan(store, cat, parser.SCORE_MIN, parser.SCORE_MAX);
  if (rows.length === 0) {
    return ["OK 0"];
  }
  rows.sort(compareRows);
  let shown = k;
  if (shown > rows.length) {
    shown = rows.length;
  }
  const lines = ["OK " + String(shown)];
  let pos = 0;
  while (pos < shown) {
    const event = rows[pos];
    lines.push(String(pos + 1) + " " + String(event.eid) + " " +
      String(riskOf(event)) + " " + String(event.score) + " " + event.host);
    pos += 1;
  }
  return lines;
}

module.exports = { riskOf, compareRows, cmdRank };
