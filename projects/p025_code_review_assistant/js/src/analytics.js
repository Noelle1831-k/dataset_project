"use strict";

const { fmt2 } = require("./algo");

function findExtremes(entries) {
  let best = null;
  let worst = null;
  const ids = Array.from(entries.keys()).sort((a, b) => a - b);
  for (const eid of ids) {
    const millis = entries.get(eid).report.millis;
    if (best === null || millis > best.score || (millis === best.score && eid < best.id)) {
      best = { id: eid, score: millis };
    }
    if (worst === null || millis < worst.score || (millis === worst.score && eid < worst.id)) {
      worst = { id: eid, score: millis };
    }
  }
  return { best, worst };
}

function summarize(entries) {
  if (entries.size === 0) {
    return null;
  }
  const ids = Array.from(entries.keys()).sort((a, b) => a - b);
  const letters = { A: 0, B: 0, C: 0, D: 0, F: 0 };
  let total = 0;
  for (const eid of ids) {
    const ent = entries.get(eid);
    total += ent.report.millis;
    letters[ent.report.grade] += 1;
  }
  const { best, worst } = findExtremes(entries);
  const average = Math.floor(total / ids.length);
  const tally = ["A", "B", "C", "D", "F"].map((key) => letters[key]).join("/");
  return { count: ids.length, best: best.id, worst: worst.id, average, tally };
}

function statsLines(entries) {
  const summary = summarize(entries);
  if (summary === null) {
    return null;
  }
  return [
    `STATS entries=${summary.count} best=${summary.best} worst=${summary.worst} avg=${fmt2(summary.average)} letters=${summary.tally}`,
  ];
}

module.exports = { findExtremes, summarize, statsLines };
