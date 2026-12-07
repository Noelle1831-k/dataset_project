"use strict";

const { parseInteger, validCat } = require("./parser");

function matches(entry, cat, low, high) {
  if (cat !== "ALL" && entry.cat !== cat) {
    return false;
  }
  if (entry.cents < low || entry.cents > high) {
    return false;
  }
  return true;
}

function handleList(store, tokens) {
  if (tokens.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const cat = tokens[1];
  if (cat !== "ALL" && !validCat(cat)) {
    return ["ERR BAD_CAT"];
  }
  const low = parseInteger(tokens[2]);
  const high = parseInteger(tokens[3]);
  if (low === null || high === null || low > high || high > 1000000000) {
    return ["ERR BAD_RANGE"];
  }
  const rows = [];
  for (const entry of store.items) {
    if (matches(entry, cat, low, high)) {
      rows.push(entry);
    }
  }
  rows.sort((a, b) => a.day - b.day || a.eid - b.eid);
  const lines = ["LIST " + String(rows.length)];
  for (const entry of rows) {
    lines.push(String(entry.eid) + " " + entry.kind + " " + entry.cat + " "
      + String(entry.cents) + " " + String(entry.day));
  }
  return lines;
}

module.exports = { matches, handleList };
