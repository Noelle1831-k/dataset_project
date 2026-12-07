"use strict";

function meanHits(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function medianHits(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice();
  ordered.sort((left, right) => left - right);
  const n = ordered.length;
  const mid = Math.floor(n / 2);
  if (n % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function enabledRateBp(enabled, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor((enabled * 10000) / count);
}

function collect(store) {
  const rows = store.ordered();
  const values = [];
  let total = 0;
  let maxsev = 0;
  let enabled = 0;
  for (const rule of rows) {
    values.push(rule.hits);
    total += rule.hits;
    if (rule.sev > maxsev) {
      maxsev = rule.sev;
    }
    if (rule.en) {
      enabled += 1;
    }
  }
  return { rows, values, total, maxsev, enabled };
}

function stats(store) {
  const data = collect(store);
  const count = data.rows.length;
  if (count === 0) {
    return "STATS 0 0 0 0 0 0";
  }
  const mean = Math.floor(data.total / count);
  const median = medianHits(data.values);
  const rate = enabledRateBp(data.enabled, count);
  return "STATS " + count + " " + data.total + " " + mean + " " +
    median + " " + data.maxsev + " " + rate;
}

module.exports = { meanHits, medianHits, enabledRateBp, stats };
