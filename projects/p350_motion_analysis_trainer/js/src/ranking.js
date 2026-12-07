"use strict";

const { MAX_RECORDS } = require("./parser");
const { compareDesc } = require("./query");

function ranked(records) {
  const ordered = records.slice();
  ordered.sort(compareDesc);
  return ordered;
}

function topK(store, k, sport) {
  let pool;
  if (sport === null) {
    pool = store.allRecords();
  } else {
    pool = store.bySport(sport);
  }
  const ordered = ranked(pool);
  let limit = k;
  if (limit > MAX_RECORDS) {
    limit = MAX_RECORDS;
  }
  if (limit >= ordered.length) {
    return ordered;
  }
  return ordered.slice(0, limit);
}

function formatRanking(rows) {
  const lines = ["TOPK " + rows.length];
  let pos = 1;
  for (const rec of rows) {
    lines.push("RANK " + pos + " " + rec.id + " " + rec.score + " " + rec.athlete);
    pos += 1;
  }
  return lines;
}

module.exports = { ranked, topK, formatRanking };
