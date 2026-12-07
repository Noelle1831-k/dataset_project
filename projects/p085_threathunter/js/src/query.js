"use strict";

const parser = require("./parser");

function passes(event, cat, lo, hi) {
  if (cat !== "ALL" && event.cat !== cat) {
    return false;
  }
  if (event.score < lo) {
    return false;
  }
  if (event.score > hi) {
    return false;
  }
  return true;
}

function rowText(event) {
  return String(event.eid) + " " + event.host + " " + event.cat + " " +
    String(event.score) + " " + String(event.ts);
}

function scan(store, cat, lo, hi) {
  const rows = [];
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const event = store.get(ids[i]);
    if (passes(event, cat, lo, hi)) {
      rows.push(event);
    }
  }
  return rows;
}

function cmdFind(store, args) {
  if (args.length !== 3) {
    return ["ERR E_CMD"];
  }
  const cat = args[0];
  if (cat !== "ALL" && !parser.validCategory(cat)) {
    return ["ERR E_CAT"];
  }
  const lo = parser.parseInteger(args[1], parser.SCORE_MIN, parser.SCORE_MAX);
  if (lo === null) {
    return ["ERR E_RANGE"];
  }
  const hi = parser.parseInteger(args[2], parser.SCORE_MIN, parser.SCORE_MAX);
  if (hi === null) {
    return ["ERR E_RANGE"];
  }
  if (lo > hi) {
    return ["ERR E_RANGE"];
  }
  const rows = scan(store, cat, lo, hi);
  const lines = ["OK " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(rowText(rows[i]));
  }
  return lines;
}

module.exports = { passes, rowText, scan, cmdFind };
