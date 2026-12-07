"use strict";

const parser = require("./parser");

const ERR = parser.ERR;

function windowScan(item, lo, hi) {
  let count = 0;
  let total = 0;
  const hits = [];
  for (let i = 0; i < item.size(); i += 1) {
    const x = item.xs[i];
    if (x < lo || x > hi) {
      continue;
    }
    count += 1;
    total += item.ys[i];
    hits.push(i + 1);
  }
  return { count, total, hits };
}

function handleRange(store, toks) {
  if (toks.length !== 4) {
    return ERR.SYNTAX;
  }
  const item = store.get(toks[1]);
  if (item === null) {
    return ERR.NO_DS;
  }
  const lo = parser.parseCoord(toks[2]);
  const hi = parser.parseCoord(toks[3]);
  if (lo === null || hi === null) {
    return ERR.ARG;
  }
  const scan = windowScan(item, lo, hi);
  const tag = scan.hits.length > 0 ? scan.hits.join(",") : "-";
  return "OK count=" + scan.count + " sy=" + scan.total + " idx=" + tag;
}

function handleList(store, toks) {
  if (toks.length !== 1) {
    return ERR.SYNTAX;
  }
  const ids = store.sortedIds();
  if (ids.length === 0) {
    return "OK c=0 -";
  }
  const parts = [];
  for (let i = 0; i < ids.length; i += 1) {
    const item = store.get(ids[i]);
    parts.push(ids[i] + ":" + item.name + ":" + item.size());
  }
  return "OK c=" + ids.length + " " + parts.join(" ");
}

module.exports = { windowScan, handleRange, handleList };
