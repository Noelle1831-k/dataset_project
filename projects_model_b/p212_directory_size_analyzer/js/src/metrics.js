"use strict";

const domain = require("./domain");
const search = require("./search");

function computeStats(entities, total) {
  const count = entities.length;
  if (count === 0) {
    return { count: 0, total: 0, mean: 0, median: 0, p90: 0, max: 0, min: 0, outliers: 0, tiers: 0 };
  }
  const mean = Math.floor(total / count);
  const asc = entities.slice().sort((a, b) => {
    if (a.bytes !== b.bytes) return a.bytes - b.bytes;
    if (a.id < b.id) return -1;
    if (a.id > b.id) return 1;
    return 0;
  });
  const median = count % 2 === 1
    ? asc[Math.floor(count / 2)].bytes
    : Math.floor((asc[count / 2 - 1].bytes + asc[count / 2].bytes) / 2);
  const p90 = asc[Math.floor(((count - 1) * 90) / 100)].bytes;
  const outliers = entities.filter((ent) => ent.bytes > 2 * mean).length;
  const tiers = new Set(entities.map((ent) => ent.tier)).size;
  return {
    count: count, total: total, mean: mean, median: median, p90: p90,
    max: asc[count - 1].bytes, min: asc[0].bytes, outliers: outliers, tiers: tiers,
  };
}

function renderReport(registry, pressureBand) {
  const stats = computeStats(search.ancestors(registry), registry.totalBytes());
  const lines = ["OK REPORT count=" + stats.count + " total=" + stats.total
    + " mean=" + stats.mean + " median=" + stats.median + " p90=" + stats.p90
    + " max=" + stats.max + " min=" + stats.min + " outliers=" + stats.outliers
    + " tiers=" + stats.tiers + " pressure=" + pressureBand];
  const buckets = new Map();
  for (const ent of registry.sortedEntities()) {
    const pair = buckets.get(ent.tier) || [0, 0];
    buckets.set(ent.tier, [pair[0] + ent.bytes, pair[1] + 1]);
  }
  const ordered = Array.from(buckets.entries()).sort((left, right) => {
    if (left[1][0] !== right[1][0]) return right[1][0] - left[1][0];
    if (left[0] < right[0]) return -1;
    if (left[0] > right[0]) return 1;
    return 0;
  });
  for (const [name, pair] of ordered) {
    lines.push("TIER bytes=" + pair[0] + " count=" + pair[1] + " name=" + name);
  }
  const top = search.ancestors(registry).slice(0, 3);
  top.forEach((ent, index) => {
    lines.push("TOP rank=" + (index + 1) + " id=" + ent.id + " bytes=" + ent.bytes);
  });
  return lines;
}

function renderFilter(registry, pairs) {
  const result = search.filterEntities(registry, pairs);
  const lines = ["OK FILTER count=" + result.count + " total=" + result.total
    + " shown=" + result.rows.length];
  for (const row of result.rows) {
    const ent = row.entity;
    lines.push("ROW rank=" + row.rank + " id=" + ent.id + " path=" + ent.path
      + " tier=" + ent.tier + " bytes=" + ent.bytes + " files=" + ent.files
      + " depth=" + ent.depth + " status=" + ent.status);
  }
  return lines;
}

function renderInspect(registry, id) {
  const ent = registry.require(id);
  const place = search.rankOf(registry, id);
  return "OK INSPECT id=" + ent.id + " path=" + ent.path + " tier=" + ent.tier
    + " bytes=" + ent.bytes + " files=" + ent.files + " depth=" + ent.depth
    + " status=" + ent.status + " rank=" + place.rank + " of=" + place.of
    + " share_bp=" + domain.shareBp(ent.bytes, registry.totalBytes());
}

module.exports = { computeStats, renderFilter, renderInspect, renderReport };
