"use strict";

const parser = require("./parser");

function recordScore(rec) {
  const weight = parser.severityWeight(rec.sev);
  let base = weight * 100;
  if (rec.status === "open") {
    base += 50;
  }
  let tags = rec.tags.length;
  if (tags > 5) {
    tags = 5;
  }
  base += tags * 10;
  return base;
}

function compareRecords(a, b) {
  const sa = recordScore(a);
  const sb = recordScore(b);
  if (sa !== sb) {
    return sb - sa;
  }
  if (a.ts !== b.ts) {
    return b.ts - a.ts;
  }
  return a.id - b.id;
}

function sortRecords(records) {
  const ordered = records.slice();
  ordered.sort(compareRecords);
  return ordered;
}

function bestRecord(records) {
  if (records.length === 0) {
    return null;
  }
  return sortRecords(records)[0];
}

function cmdRank(store, tokens) {
  if (tokens.length !== 3) {
    return ["ERR ARG"];
  }
  const project = tokens[1];
  if (project !== "*" && !parser.validSlug(project, 32)) {
    return ["ERR PROJ"];
  }
  const limit = parser.parsePosId(tokens[2]);
  if (limit === null || limit > 1000) {
    return ["ERR ARG"];
  }
  const pool = [];
  const ids = store.ids();
  for (let i = 0; i < ids.length; i += 1) {
    const rec = store.get(ids[i]);
    if (project !== "*" && rec.project !== project) {
      continue;
    }
    pool.push(rec);
  }
  const ordered = sortRecords(pool);
  let shown = ordered.length;
  if (shown > limit) {
    shown = limit;
  }
  const lines = ["RANK " + shown];
  let pos = 1;
  for (let i = 0; i < shown; i += 1) {
    const rec = ordered[i];
    lines.push(pos + " " + rec.id + " " + recordScore(rec));
    pos += 1;
  }
  return lines;
}

module.exports = { recordScore, compareRecords, sortRecords, bestRecord, cmdRank };
