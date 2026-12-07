"use strict";

const { STATUS_ACTIVE, STATUS_DOWNED, STATUS_EXTRACTED } = require("./domain");

const LOW_HEALTH = 25;

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function percentile(values, pct) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((left, right) => left - right);
  const index = Math.floor((pct * (ordered.length - 1)) / 100);
  return ordered[index];
}

function summarize(runners) {
  const total = runners.length;
  const distances = runners.map((runner) => runner.distance);
  const counts = { [STATUS_ACTIVE]: 0, [STATUS_DOWNED]: 0, [STATUS_EXTRACTED]: 0 };
  let killsTotal = 0;
  let suppliesTotal = 0;
  let scoreTotal = 0;
  let bestScore = 0;
  for (const runner of runners) {
    counts[runner.status] += 1;
    killsTotal += runner.kills;
    suppliesTotal += runner.supplies;
    scoreTotal += runner.score;
    if (runner.score > bestScore) {
      bestScore = runner.score;
    }
  }
  const distanceTotal = distances.reduce((acc, value) => acc + value, 0);
  return {
    total,
    active: counts[STATUS_ACTIVE],
    downed: counts[STATUS_DOWNED],
    extracted: counts[STATUS_EXTRACTED],
    distanceTotal,
    distanceAvg: total === 0 ? 0 : Math.floor(distanceTotal / total),
    distanceMedian: median(distances),
    distanceP90: percentile(distances, 90),
    killsTotal,
    suppliesTotal,
    scoreTotal,
    bestScore,
  };
}

function renderReport(summary, board) {
  const lines = [
    `REPORT total=${summary.total} active=${summary.active} downed=${summary.downed} extracted=${summary.extracted}`,
    `STATS distance_total=${summary.distanceTotal} distance_avg=${summary.distanceAvg} ` +
      `distance_median=${summary.distanceMedian} distance_p90=${summary.distanceP90} ` +
      `kills_total=${summary.killsTotal} supplies_total=${summary.suppliesTotal} ` +
      `score_total=${summary.scoreTotal} best_score=${summary.bestScore}`,
  ];
  board.forEach((runner, index) => {
    lines.push(`LEADERBOARD rank=${index + 1} runner=${runner.rid} score=${runner.score} dist=${runner.distance} kills=${runner.kills}`);
  });
  return lines;
}

function renderFilter(hits) {
  const lines = hits.map((runner) =>
    `FILTER runner=${runner.rid} class=${runner.archetype} status=${runner.status} dist=${runner.distance} score=${runner.score}`);
  lines.push(`TOTAL matches=${hits.length}`);
  return lines;
}

function renderInspect(runner) {
  const alert = runner.health <= LOW_HEALTH ? "LOW" : "OK";
  return `INSPECT runner=${runner.rid} class=${runner.archetype} status=${runner.status} ` +
    `pace=${runner.pace} health=${runner.health} stamina=${runner.stamina} supplies=${runner.supplies} ` +
    `dist=${runner.distance} kills=${runner.kills} score=${runner.score} alert=${alert}`;
}

module.exports = { LOW_HEALTH, median, percentile, summarize, renderReport, renderFilter, renderInspect };
