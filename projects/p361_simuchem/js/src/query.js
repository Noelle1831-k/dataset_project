"use strict";

const { parseVerdict } = require("./parser");

function selectAll(store) {
  const runs = store.runs.slice();
  runs.sort((a, b) => a.runId - b.runId);
  return runs;
}

function selectByVerdict(store, verdict) {
  const out = [];
  for (const rec of store.runs) {
    if (rec.verdict === verdict) {
      out.push(rec);
    }
  }
  out.sort((a, b) => a.runId - b.runId);
  return out;
}

function filterQuery(store, rawFilter) {
  if (rawFilter === null || rawFilter === undefined) {
    return { rows: selectAll(store), error: null };
  }
  const canonical = parseVerdict(rawFilter);
  if (canonical === null) {
    return { rows: [], error: "BADARG" };
  }
  return { rows: selectByVerdict(store, canonical), error: null };
}

function scanRange(store, lowId, highId) {
  const rows = [];
  for (const rec of store.runs) {
    if (rec.runId < lowId) {
      continue;
    }
    if (rec.runId > highId) {
      continue;
    }
    rows.push(rec);
  }
  rows.sort((a, b) => a.runId - b.runId);
  return rows;
}

function findRun(store, runId) {
  for (const rec of store.runs) {
    if (rec.runId === runId) {
      return rec;
    }
  }
  return null;
}

function countByVerdict(store) {
  let exergic = 0;
  let endergic = 0;
  let neutral = 0;
  for (const rec of store.runs) {
    if (rec.verdict === "EXERGIC") {
      exergic += 1;
    } else if (rec.verdict === "ENDERGIC") {
      endergic += 1;
    } else {
      neutral += 1;
    }
  }
  return [exergic, endergic, neutral];
}

function idsOf(rows) {
  const out = [];
  for (const rec of rows) {
    out.push(rec.runId);
  }
  return out;
}

module.exports = {
  selectAll,
  selectByVerdict,
  filterQuery,
  scanRange,
  findRun,
  countByVerdict,
  idsOf
};
