"use strict";

const metrics = require("./metrics");

const METRICS = {
  score: "score",
  goals: "goals",
  assists: "assists",
  shots: "shots",
  possession: "possession_avg",
  accuracy: "accuracy",
};

function rankTeams(registry, metric, top, minGames, minPossession) {
  const rows = [];
  for (const team of registry.allTeams()) {
    const data = metrics.aggregate(team);
    if (data.games < minGames) continue;
    if (data.possession_avg < minPossession) continue;
    const row = { ...data, value: data[METRICS[metric]] };
    rows.push(row);
  }
  rows.sort((left, right) => {
    if (right.value !== left.value) return right.value - left.value;
    if (right.score !== left.score) return right.score - left.score;
    if (left.id < right.id) return -1;
    if (left.id > right.id) return 1;
    return 0;
  });
  return rows.slice(0, top);
}

function filterSummary(rows) {
  let games = 0;
  for (const row of rows) games += row.games;
  return { count: rows.length, games };
}

module.exports = { METRICS, rankTeams, filterSummary };
