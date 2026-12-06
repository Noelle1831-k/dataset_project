"use strict";

// Deterministic multi-key ordering and top-K selection.

const { ERR, fail, parseInteger } = require("./parser");

function valueOf(table, rid, idx) {
  return table.values(rid)[idx];
}

function sortKey(table, rid, idx, descending) {
  const value = valueOf(table, rid, idx);
  const primary = descending ? -value : value;
  return [primary, rid];
}

function compareKeys(a, b) {
  if (a[0] !== b[0]) {
    return a[0] < b[0] ? -1 : 1;
  }
  if (a[1] !== b[1]) {
    return a[1] < b[1] ? -1 : 1;
  }
  return 0;
}

function rankedIds(table, idx, descending) {
  const ids = table.rowIds();
  const keyed = ids.map((rid) => ({ rid: rid, key: sortKey(table, rid, idx, descending) }));
  keyed.sort((a, b) => compareKeys(a.key, b.key));
  return keyed.map((entry) => entry.rid);
}

function topK(table, idx, k) {
  const ordered = rankedIds(table, idx, true);
  const picked = [];
  for (let i = 0; i < ordered.length; i += 1) {
    if (picked.length >= k) {
      break;
    }
    const rid = ordered[i];
    picked.push({ rid: rid, value: valueOf(table, rid, idx) });
  }
  return picked;
}

function handleTop(store, hist, args) {
  if (args.length !== 3) {
    fail(ERR.SYNTAX);
    return;
  }
  const table = store.table(args[0]);
  if (table === null) {
    fail(ERR.NO_TABLE);
    return;
  }
  const idx = table.colIndex(args[1]);
  if (idx < 0) {
    fail(ERR.NO_COL);
    return;
  }
  const k = parseInteger(args[2]);
  if (k === null || k < 0) {
    fail(ERR.BAD_ARG);
    return;
  }
  const picked = topK(table, idx, k);
  for (let i = 0; i < picked.length; i += 1) {
    console.log("TOP " + String(picked[i].rid) + " " + String(picked[i].value));
  }
  console.log("END " + String(picked.length));
}

module.exports = { valueOf, sortKey, compareKeys, rankedIds, topK, handleTop };
