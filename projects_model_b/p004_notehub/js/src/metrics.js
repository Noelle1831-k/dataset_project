"use strict";
// Integer-only statistical rollups for grouped notebook reports.
const lexer = require("./lexer");

function scoreStats(scores) {
  const ordered = scores.slice().sort((left, right) => left - right);
  const count = ordered.length;
  let total = 0;
  for (const value of ordered) total += value;
  const mean = Math.floor(total / count);
  const median = ordered[Math.floor((count - 1) / 2)];
  const rank = Math.floor((9 * count + 9) / 10);
  const p90 = ordered[rank - 1];
  let outliers = 0;
  for (const value of ordered) {
    if (value < 25 || value > 75) outliers += 1;
  }
  return {
    count, mean, median, min: ordered[0], max: ordered[count - 1], p90, outliers,
  };
}

function evaluateMetrics(registry, fields) {
  if (!lexer.checkKeys(fields, ["group"])) return { ok: false, code: "ARG" };
  const group = fields.group === undefined ? "lang" : fields.group;
  if (!["lang", "topic", "status"].includes(group)) {
    return { ok: false, code: "ARG" };
  }
  const buckets = {};
  for (const note of registry.allNotes()) {
    const key = note[group];
    if (buckets[key] === undefined) buckets[key] = [];
    buckets[key].push(note);
  }
  const lines = [];
  for (const key of Object.keys(buckets).sort()) {
    const notes = buckets[key];
    const stats = scoreStats(notes.map((note) => note.score));
    let active = 0;
    let archived = 0;
    for (const note of notes) {
      if (note.status === "active") active += 1;
      if (note.status === "archived") archived += 1;
    }
    lines.push(`GROUP key=${key} count=${stats.count} mean=${stats.mean} ` +
      `median=${stats.median} min=${stats.min} max=${stats.max} ` +
      `p90=${stats.p90} active=${active} archived=${archived} ` +
      `outliers=${stats.outliers}`);
  }
  if (lines.length === 0) lines.push("RESULT groups=0");
  return { ok: true, lines };
}

module.exports = { scoreStats, evaluateMetrics };
