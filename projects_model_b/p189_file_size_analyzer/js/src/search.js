"use strict";

const { compareRecords } = require("./domain");

function inCategory(record, category) {
  return category === "*" || record.category === category;
}

function filterRecords(records, category, minimum, maximum) {
  const rows = [];
  for (const record of records) {
    if (!inCategory(record, category)) continue;
    if (record.size < minimum || record.size > maximum) continue;
    rows.push(record);
  }
  rows.sort(compareRecords);
  return rows;
}

function leaderboard(records, limit) {
  const ordered = records.slice();
  ordered.sort(compareRecords);
  if (limit < ordered.length) return ordered.slice(0, limit);
  return ordered;
}

module.exports = { inCategory, filterRecords, leaderboard };
