"use strict";

const search = require("./search");
const { truncDiv } = require("./domain");

function evaluateMetrics(dataset) {
  const values = dataset.values.slice().sort((left, right) => left - right);
  const n = values.length;
  let total = 0;
  for (const value of values) {
    total += value;
  }
  const counts = new Map();
  for (const value of values) {
    counts.set(value, (counts.get(value) || 0) + 1);
  }
  const keys = Array.from(counts.keys()).sort((left, right) => left - right);
  let mode = values[0];
  let best = 0;
  for (const value of keys) {
    const current = counts.get(value);
    if (current > best) {
      best = current;
      mode = value;
    }
  }
  const mean100 = truncDiv(total * 100, n);
  let median100;
  if (n % 2 === 1) {
    median100 = values[Math.floor(n / 2)] * 100;
  } else {
    const pair = values[n / 2 - 1] + values[n / 2];
    median100 = truncDiv(pair * 100, 2);
  }
  const extremes = search.resolveExtremes(dataset);
  return {
    n,
    distinct: keys.length,
    sum: total,
    mean100,
    median100,
    mode,
    min: extremes.smallest,
    max: extremes.largest,
  };
}

function renderRegister(dsId, label) {
  return `OK REGISTER ds=${dsId} label=${label}`;
}

function renderAdd(dsId, value, total) {
  return `OK ADD ds=${dsId} value=${value} n=${total}`;
}

function renderFreq(dataset, rows) {
  const lines = [`FREQ ds=${dataset.dsId} rows=${rows.length}`];
  for (const row of rows) {
    lines.push(`ROW value=${row.value} count=${row.count}`);
  }
  return lines;
}

function renderLeaderboard(dataset, rows, limit) {
  const total = dataset.values.length;
  const lines = [`LEADERBOARD ds=${dataset.dsId} k=${limit}`];
  let rank = 1;
  for (const row of rows) {
    const share = truncDiv(row.count * 10000, total);
    lines.push(`RANK rank=${rank} value=${row.value} count=${row.count} share10000=${share}`);
    rank += 1;
  }
  return lines;
}

function renderStats(dataset, summary) {
  return (
    `STATS ds=${dataset.dsId} n=${summary.n} distinct=${summary.distinct} ` +
    `sum=${summary.sum} mean100=${summary.mean100} median100=${summary.median100} ` +
    `mode=${summary.mode} min=${summary.min} max=${summary.max}`
  );
}

function renderFilter(dataset, low, high, scan) {
  const total = dataset.values.length;
  const ratio = truncDiv(scan.inside * 10000, total);
  return (
    `FILTER ds=${dataset.dsId} lo=${low} hi=${high} in=${scan.inside} ` +
    `below=${scan.below} above=${scan.above} ratio10000=${ratio}`
  );
}

function renderInspect(dataset, revision, depth, lastOp) {
  return (
    `INSPECT ds=${dataset.dsId} label=${dataset.label} n=${dataset.values.length} ` +
    `distinct=${new Set(dataset.values).size} created=${dataset.created} ` +
    `version=${revision} journal=${depth} last=${lastOp}`
  );
}

function renderRollback(undone, revision) {
  return `ROLLBACK undone=${undone} version=${revision}`;
}

module.exports = {
  evaluateMetrics,
  renderRegister,
  renderAdd,
  renderFreq,
  renderLeaderboard,
  renderStats,
  renderFilter,
  renderInspect,
  renderRollback,
};
