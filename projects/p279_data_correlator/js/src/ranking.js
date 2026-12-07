"use strict";

const parser = require("./parser");
const storeMod = require("./store");
const analytics = require("./analytics");

const ERR = parser.ERR;

function collect(store) {
  const rows = [];
  const ids = store.sortedIds();
  for (let i = 0; i < ids.length; i += 1) {
    const item = store.get(ids[i]);
    if (item === null || item.size() < 2) {
      continue;
    }
    const value = analytics.pearsonBps(item);
    if (value === null) {
      continue;
    }
    rows.push({ id: ids[i], value });
  }
  return rows;
}

function rankRows(rows, limit) {
  const ordered = rows.slice();
  ordered.sort(function cmp(left, right) {
    const la = Math.abs(left.value);
    const ra = Math.abs(right.value);
    if (la !== ra) {
      return ra - la;
    }
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
  const picked = [];
  for (let i = 0; i < ordered.length; i += 1) {
    if (i >= limit) {
      break;
    }
    picked.push(ordered[i]);
  }
  return picked;
}

function handleTop(store, toks) {
  if (toks.length !== 2) {
    return ERR.SYNTAX;
  }
  const limit = parser.parsePositive(toks[1], 1, storeMod.MAX_DATASETS);
  if (limit === null) {
    return ERR.ARG;
  }
  const picked = rankRows(collect(store), limit);
  if (picked.length === 0) {
    return "OK c=0 -";
  }
  const parts = [];
  for (let i = 0; i < picked.length; i += 1) {
    parts.push(picked[i].id + ":" + picked[i].value);
  }
  return "OK c=" + picked.length + " " + parts.join(" ");
}

module.exports = { collect, rankRows, handleTop };
