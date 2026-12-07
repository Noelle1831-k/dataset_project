"use strict";
// Integer statistical rollups and canonical group formatting.
function summarize(values) {
  if (values.length === 0) {
    return null;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let total = 0;
  for (let index = 0; index < ordered.length; index += 1) {
    total += ordered[index];
  }
  const mean = Math.floor(total / count);
  let median;
  if (count % 2 === 1) {
    median = ordered[Math.floor(count / 2)];
  } else {
    median = Math.floor((ordered[count / 2 - 1] + ordered[count / 2]) / 2);
  }
  const rank = Math.floor((90 * count + 99) / 100);
  const p90 = ordered[Math.max(0, rank - 1)];
  return {
    count,
    total,
    mean,
    median,
    min: ordered[0],
    max: ordered[ordered.length - 1],
    p90
  };
}

function groupValues(records, by) {
  const buckets = new Map();
  for (const record of records) {
    const key = by === "kind" ? record.kind : record.folder;
    if (!buckets.has(key)) {
      buckets.set(key, []);
    }
    buckets.get(key).push(record.size);
  }
  const groups = [];
  for (const [key, values] of buckets.entries()) {
    groups.push({ key, values });
  }
  groups.sort((left, right) => {
    if (left.key < right.key) return -1;
    if (left.key > right.key) return 1;
    return 0;
  });
  return groups;
}

function formatGroup(key, values) {
  const stats = summarize(values);
  return `GROUP key=${key} count=${stats.count} total=${stats.total} ` +
    `mean=${stats.mean} median=${stats.median} min=${stats.min} ` +
    `max=${stats.max} p90=${stats.p90}`;
}

module.exports = { summarize, groupValues, formatGroup };
