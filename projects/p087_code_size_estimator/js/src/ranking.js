"use strict";

const { codeLines } = require("./store");

function metricValue(entry, metric) {
  const code = codeLines(entry);
  if (metric === "loc") {
    return entry.loc;
  }
  if (metric === "code") {
    return code;
  }
  if (metric === "blank") {
    return entry.blank;
  }
  if (metric === "comment") {
    return entry.comment;
  }
  if (metric === "cplx") {
    return entry.cplx;
  }
  if (metric === "density") {
    return Math.floor((code * 10000) / entry.loc);
  }
  return Math.floor((entry.cplx * 100) / entry.loc);
}

function compareRank(a, b, metric) {
  const va = metricValue(a, metric);
  const vb = metricValue(b, metric);
  if (va !== vb) {
    return vb - va;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function rank(store, k, metric) {
  return store.allEntries().sort((a, b) => compareRank(a, b, metric)).slice(0, k);
}

function formatRank(entries, metric) {
  if (entries.length === 0) {
    return "OK RANK 0";
  }
  const parts = [];
  for (const entry of entries) {
    parts.push(entry.id + ":" + metricValue(entry, metric));
  }
  return "OK RANK " + entries.length + " " + parts.join(" ");
}

module.exports = { metricValue, compareRank, rank, formatRank };
