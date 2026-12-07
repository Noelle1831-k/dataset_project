"use strict";
// Predicate filtering, range scans and multi-key top-K ranking.
const domain = require("./domain");

function filterRecords(registry, scope) {
  const rows = [];
  for (const rec of registry.liveRecords()) {
    if (domain.inScope(rec, scope)) rows.push(rec);
  }
  return rows;
}

function rankCategories(registry, k) {
  const totals = registry.spendByCategory();
  let total = 0;
  for (const value of totals.values()) total += value;
  const pairs = Array.from(totals.entries());
  pairs.sort((a, b) => {
    if (a[1] !== b[1]) return b[1] - a[1];
    if (a[0] < b[0]) return -1;
    return a[0] > b[0] ? 1 : 0;
  });
  const rows = [];
  const kept = pairs.slice(0, k);
  for (let i = 0; i < kept.length; i += 1) {
    const cents = kept[i][1];
    const share = total > 0 ? Math.floor((cents * 10000) / total) : 0;
    rows.push({ rank: i + 1, name: kept[i][0], cents, share });
  }
  return { rows, total, categories: pairs.length };
}

function scanDays(records) {
  let best = 0;
  for (const rec of records) {
    if (rec.day > best) best = rec.day;
  }
  return best;
}

module.exports = { filterRecords, rankCategories, scanDays };
