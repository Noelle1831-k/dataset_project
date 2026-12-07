"use strict";

const parser = require("./parser");

function matches(ent, kindFilter, lo, hi) {
  if (ent.amount < lo || ent.amount > hi) {
    return false;
  }
  return kindFilter === "all" || ent.kind === kindFilter;
}

function sortRows(a, b) {
  if (a.amount !== b.amount) {
    return b.amount - a.amount;
  }
  if (a.eid < b.eid) {
    return -1;
  }
  if (a.eid > b.eid) {
    return 1;
  }
  return 0;
}

function runList(store, toks) {
  if (toks.length !== 4) {
    return { err: "E_ARG", lines: [] };
  }
  const kindFilter = toks[1];
  if (kindFilter !== "inc" && kindFilter !== "exp" && kindFilter !== "all") {
    return { err: "E_KIND", lines: [] };
  }
  const lo = parser.parseBound(toks[2]);
  if (lo === null) {
    return { err: "E_ARG", lines: [] };
  }
  const hi = parser.parseBound(toks[3]);
  if (hi === null) {
    return { err: "E_ARG", lines: [] };
  }
  if (lo > hi) {
    return { err: "E_RANGE", lines: [] };
  }
  const rows = [];
  for (const ent of store.items.values()) {
    if (matches(ent, kindFilter, lo, hi)) {
      rows.push(ent);
    }
  }
  rows.sort(sortRows);
  const lines = rows.map((ent) => ent.line());
  lines.push("CNT " + rows.length);
  return { err: null, lines: lines };
}

module.exports = { matches, sortRows, runList };
