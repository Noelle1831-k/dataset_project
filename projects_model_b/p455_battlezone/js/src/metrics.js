"use strict";

function median(values) {
  if (values.length === 0) return 0;
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function collectStats(repo) {
  const living = repo.alive();
  const every = repo.all();
  const hpValues = living.map((tank) => tank.hp);
  const hpSum = hpValues.reduce((total, value) => total + value, 0);
  const scoreValues = every.map((tank) => tank.score);
  return {
    total: repo.count(),
    alive: living.length,
    kills: every.reduce((total, tank) => total + tank.kills, 0),
    shots: every.reduce((total, tank) => total + tank.shots, 0),
    hpSum,
    hpMean: living.length ? Math.floor(hpSum / living.length) : 0,
    hpMedian: median(hpValues),
    scoreSum: scoreValues.reduce((total, value) => total + value, 0),
    scoreMax: scoreValues.length ? Math.max(...scoreValues) : 0,
  };
}

function summaryLines(repo) {
  const stats = collectStats(repo);
  return [
    "ARENA size=" + repo.getSize() + " turn=" + repo.getTurn() +
      " total=" + stats.total + " alive=" + stats.alive,
    "STATS kills=" + stats.kills + " shots=" + stats.shots + " hp_sum=" + stats.hpSum +
      " hp_mean=" + stats.hpMean + " hp_median=" + stats.hpMedian +
      " score_sum=" + stats.scoreSum + " score_max=" + stats.scoreMax,
  ];
}

function rankingLines(rows) {
  return rows.map((tank, index) => "RANK rank=" + (index + 1) + " id=" + tank.ident +
    " kills=" + tank.kills + " score=" + tank.score + " hp=" + tank.hp);
}

module.exports = { median, collectStats, summaryLines, rankingLines };
