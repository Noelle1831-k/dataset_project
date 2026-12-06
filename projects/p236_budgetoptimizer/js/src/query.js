"use strict";

const P = require("./parser");

function compareList(a, b) {
  if (a.cents !== b.cents) {
    return b.cents - a.cents;
  }
  if (a.cat !== b.cat) {
    return a.cat < b.cat ? -1 : 1;
  }
  if (a.id !== b.id) {
    return a.id < b.id ? -1 : 1;
  }
  return 0;
}

function orderedEntries(pool) {
  return pool.slice().sort(compareList);
}

function listRows(state, cat) {
  let pool = Array.from(state.entries.values());
  if (cat !== undefined) {
    pool = pool.filter((entry) => entry.cat === cat);
  }
  pool = orderedEntries(pool);
  let total = 0;
  for (const entry of pool) {
    total += entry.cents;
  }
  return [pool, total];
}

function doList(state, toks) {
  let pool = [];
  let total = 0;
  if (toks.length === 2) {
    if (!P.validCat(toks[1])) {
      return P.ERR_DOMAIN;
    }
    [pool, total] = listRows(state, toks[1]);
  } else {
    [pool, total] = listRows(state);
  }
  const out = ["LIST " + pool.length + " " + total];
  for (const entry of pool) {
    out.push(entry.id + " " + entry.kind + " " + entry.cat + " " + entry.cents);
  }
  return out.join("\n");
}

module.exports = { orderedEntries, listRows, doList };
