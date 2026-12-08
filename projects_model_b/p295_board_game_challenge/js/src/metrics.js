"use strict";

const dom = require("./domain");

function scoreLine(challenge) {
  return `SCORE id=${challenge.cid} status=${challenge.status} score=${challenge.score} ` +
    `weight=${dom.weightOf(challenge)} weighted=${dom.weightedOf(challenge)} ` +
    `progress=${dom.progressOf(challenge)} stars=${dom.starsFor(challenge)}`;
}

function queryLines(rows) {
  const lines = [`QUERY count=${rows.length}`];
  rows.forEach((challenge, index) => {
    lines.push(`RANK ${index + 1} id=${challenge.cid} weighted=${dom.weightedOf(challenge)} ` +
      `score=${challenge.score} status=${challenge.status}`);
  });
  return lines;
}

function computeStats(registry) {
  const items = registry.all();
  const values = items.map((item) => dom.weightedOf(item)).sort((a, b) => a - b);
  const counts = registry.counts();
  const total = values.length;
  let sum = 0;
  for (const value of values) sum += value;
  const mean = total > 0 ? Math.floor(sum / total) : 0;
  let median = 0;
  let p90 = 0;
  let best = "none";
  if (total > 0) {
    const middle = Math.floor(total / 2);
    median = total % 2 === 1 ? values[middle] : Math.floor((values[middle - 1] + values[middle]) / 2);
    const rank = Math.floor((9 * total + 9) / 10);
    p90 = values[rank - 1];
    const ranked = [...items].sort((a, b) => {
      if (dom.weightedOf(a) !== dom.weightedOf(b)) return dom.weightedOf(b) - dom.weightedOf(a);
      if (a.moves !== b.moves) return a.moves - b.moves;
      return a.cid < b.cid ? -1 : (a.cid > b.cid ? 1 : 0);
    });
    best = ranked[0].cid;
  }
  return `STATS total=${total} active=${counts.active} completed=${counts.completed} ` +
    `failed=${counts.failed} mean=${mean} median=${median} p90=${p90} best=${best}`;
}

module.exports = { scoreLine, queryLines, computeStats };
