"use strict";
function applyFilter(records, symptom, low, high) {
  const matches = records.filter((r) => r.symptom === symptom && r.severity >= low && r.severity <= high);
  matches.sort((a, b) => (b.severity - a.severity) || (a.day - b.day) || a.rid.localeCompare(b.rid));
  const lines = [`OK FILTER count=${matches.length}`];
  for (const record of matches) {
    lines.push(`ITEM id=${record.rid} symptom=${record.symptom} severity=${record.severity} day=${record.day}`);
  }
  return lines;
}
function rankLeaderboard(records, topK) {
  const groups = new Map();
  for (const record of records) {
    if (!groups.has(record.symptom)) groups.set(record.symptom, []);
    groups.get(record.symptom).push(record.severity);
  }
  const rows = [];
  for (const [symptom, values] of groups) {
    let total = 0;
    for (const value of values) total += value;
    rows.push({ symptom, meanBp: Math.floor((total * 10000) / values.length), count: values.length });
  }
  rows.sort((a, b) => (b.meanBp - a.meanBp) || (b.count - a.count) || a.symptom.localeCompare(b.symptom));
  const chosen = rows.slice(0, topK);
  const lines = [`OK LEADERBOARD count=${chosen.length}`];
  chosen.forEach((row, index) => {
    lines.push(`RANK rank=${index + 1} symptom=${row.symptom} mean_bp=${row.meanBp} count=${row.count}`);
  });
  return lines;
}
module.exports = { applyFilter, rankLeaderboard };
