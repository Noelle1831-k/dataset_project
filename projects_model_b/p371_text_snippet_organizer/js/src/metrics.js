// Integer report statistics, nearest-rank percentiles and leaderboards.
"use strict";

const { requireKeys, parseIntArg } = require("./lexer");

function percentile(sortedValues, percent) {
  if (sortedValues.length === 0) {
    return 0;
  }
  const rank = Math.floor((percent * sortedValues.length + 99) / 100);
  return sortedValues[Math.max(0, rank - 1)];
}

function tagRollup(items) {
  const counts = new Map();
  for (const item of items) {
    for (const tag of item.tags) {
      counts.set(tag, (counts.get(tag) || 0) + 1);
    }
  }
  if (counts.size === 0) {
    return { unique: 0, winner: "-", winnerCount: 0 };
  }
  let winner = "";
  let winnerCount = -1;
  for (const [tag, count] of counts) {
    if (count > winnerCount || (count === winnerCount && tag < winner)) {
      winner = tag;
      winnerCount = count;
    }
  }
  return { unique: counts.size, winner, winnerCount };
}

function buildReport(items, args) {
  requireKeys(args, [], ["top"]);
  const topN = parseIntArg(args, "top", 3, 0, 20);
  const scores = items.map((item) => item.score).sort((a, b) => a - b);
  const count = items.length;
  const chars = items.reduce((total, item) => total + item.body.length, 0);
  const mean = count ? Math.floor(scores.reduce((a, b) => a + b, 0) / count) : 0;
  const p25 = percentile(scores, 25);
  const p50 = percentile(scores, 50);
  const p75 = percentile(scores, 75);
  const p90 = percentile(scores, 90);
  const rollup = tagRollup(items);
  const outliers = scores.filter((value) => value > mean * 2).length;
  const ranked = items.slice().sort((a, b) => {
    if (a.score !== b.score) return b.score - a.score;
    return a.id < b.id ? -1 : a.id > b.id ? 1 : 0;
  }).slice(0, topN);
  const leader = ranked.length ?
    ranked.map((item) => `${item.id}:${item.score}`).join(",") : "-";
  return [
    `STATS count=${count} chars=${chars} mean=${mean} median=${p50}`,
    `PERCENTILES p25=${p25} p50=${p50} p75=${p75} p90=${p90}`,
    `TAGSTAT unique=${rollup.unique} top=${rollup.winner}:${rollup.winnerCount}`,
    `OUTLIERS ${outliers}`,
    `TOP ${leader}`,
  ];
}

module.exports = { buildReport, percentile, tagRollup };
