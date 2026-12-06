"use strict";

const parser = require("./parser");

function rankCompare(a, b) {
  if (b.area !== a.area) {
    return b.area - a.area;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function ordered(state, kind) {
  let rows = state.shapes.slice();
  if (kind !== null && kind !== undefined) {
    rows = rows.filter((shape) => shape.kind === kind);
  }
  rows.sort(rankCompare);
  return rows;
}

function cmdRank(state, toks) {
  if (toks.length !== 3 && toks.length !== 4) {
    console.log("ERR SYNTAX");
    return false;
  }
  const limit = parser.parseInteger(toks[2]);
  if (!parser.inRange(limit, 1, 1000)) {
    console.log("ERR ARG");
    return false;
  }
  let kind = null;
  if (toks.length === 4) {
    kind = toks[3];
    if (!parser.validKind(kind)) {
      console.log("ERR ARG");
      return false;
    }
  }
  const rows = ordered(state, kind);
  const shown = rows.slice(0, limit);
  console.log("OK RANK " + shown.length);
  for (let i = 0; i < shown.length; i += 1) {
    const shape = shown[i];
    console.log("RANK " + (i + 1) + " " + shape.id + " " + shape.area);
  }
  return true;
}

module.exports = { ordered, cmdRank };
