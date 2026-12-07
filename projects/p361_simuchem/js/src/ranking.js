"use strict";

const KEY_FIELDS = {
  RATE: "rate",
  YIELD: "yieldPct",
  ACTIVATION: "activation",
  DELTA: "deltaE"
};

function keyValue(rec, key) {
  const field = KEY_FIELDS[key];
  if (field === undefined) {
    return 0;
  }
  return rec[field];
}

function sortDesc(rows, key) {
  const decorated = [];
  for (const rec of rows) {
    decorated.push([keyValue(rec, key), rec]);
  }
  decorated.sort((a, b) => {
    if (a[0] !== b[0]) {
      return b[0] - a[0];
    }
    return a[1].runId - b[1].runId;
  });
  return decorated;
}

function topK(store, k, key) {
  const base = sortDesc(store.runs, key);
  let limit = k;
  if (limit > base.length) {
    limit = base.length;
  }
  const out = [];
  let pos = 1;
  let idx = 0;
  while (idx < limit) {
    const pair = base[idx];
    out.push([pos, pair[1].runId, pair[0]]);
    pos += 1;
    idx += 1;
  }
  return out;
}

function rankPositions(rows, key) {
  const out = [];
  let pos = 1;
  for (const rec of rows) {
    out.push([pos, rec.runId, keyValue(rec, key)]);
    pos += 1;
  }
  return out;
}

function bestRun(store, key) {
  if (store.runs.length === 0) {
    return null;
  }
  const ranked = sortDesc(store.runs, key);
  return ranked[0][1];
}

module.exports = { KEY_FIELDS, keyValue, sortDesc, topK, rankPositions, bestRun };
