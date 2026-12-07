"use strict";

const { METRIC_NAMES } = require("./domain");

function mean(values) {
  if (values.length === 0) return 0;
  const total = values.reduce((sum, value) => sum + value, 0);
  return Math.floor((total + Math.floor(values.length / 2)) / values.length);
}

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) return ordered[middle];
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function percentile(values, percent) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((percent * ordered.length + 99) / 100);
  const index = Math.max(0, Math.min(rank - 1, ordered.length - 1));
  return ordered[index];
}

function outlierCount(values) {
  if (values.length === 0) return 0;
  const q25 = percentile(values, 25);
  const q75 = percentile(values, 75);
  const fence = q75 + 2 * (q75 - q25);
  return values.filter((value) => value > fence).length;
}

function profileLines(profile, repository) {
  const others = repository.allSorted();
  let rank = 1;
  for (const record of others) {
    if (record.hotspot() > profile.hotspot() ||
        (record.hotspot() === profile.hotspot() && record.id < profile.id)) {
      rank += 1;
    }
  }
  return [
    `OK REPORT id=${profile.id}`,
    `PROFILE id=${profile.id} cpu=${profile.cpu} mem=${profile.mem} io=${profile.io} calls=${profile.calls} total=${profile.total()} hotspot=${profile.hotspot()}`,
    `POSITION id=${profile.id} rank=${rank} of=${others.length}`,
  ];
}

function aggregateLines(repository) {
  const records = repository.allSorted();
  const lines = [`OK REPORT count=${records.length}`];
  if (records.length === 0) return lines;
  const pieces = [];
  for (const name of METRIC_NAMES) {
    const values = records.map((record) => record.metric(name));
    pieces.push(`${name}_mean=${mean(values)}`);
    pieces.push(`${name}_median=${median(values)}`);
    pieces.push(`${name}_p90=${percentile(values, 90)}`);
  }
  pieces.push(`outliers=${outlierCount(records.map((record) => record.cpu))}`);
  lines.push(`SUMMARY ${pieces.join(" ")}`);
  return lines;
}

module.exports = { mean, median, percentile, outlierCount, profileLines, aggregateLines };
