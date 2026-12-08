"use strict";

const { scoreOf, metricValue } = require("./domain");

function meanScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of scores) {
    total += value;
  }
  return Math.floor(total / scores.length);
}

function medianScore(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((left, right) => left - right);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function p90Score(scores) {
  if (scores.length === 0) {
    return 0;
  }
  const ordered = scores.slice().sort((left, right) => left - right);
  let index = Math.floor((90 * ordered.length + 99) / 100) - 1;
  if (index < 0) {
    index = 0;
  }
  return ordered[index];
}

function summarize(players) {
  let goals = 0;
  let assists = 0;
  let saves = 0;
  const scores = [];
  for (const player of players) {
    goals += player.goals;
    assists += player.assists;
    saves += player.saves;
    scores.push(scoreOf(player));
  }
  const mean = meanScore(scores);
  let outliers = 0;
  for (const value of scores) {
    if (mean > 0 && value > mean * 2) {
      outliers += 1;
    }
  }
  return {
    count: players.length, goals, assists, saves, mean_score: mean,
    median_score: medianScore(scores), p90_score: p90Score(scores), outliers,
  };
}

function formatPlayer(player) {
  return `PLAYER id=${player.pid} name=${player.name} sport=${player.sport} ` +
    `role=${player.role} goals=${player.goals} assists=${player.assists} ` +
    `saves=${player.saves} score=${scoreOf(player)}`;
}

function formatRank(index, player, metric) {
  return `RANK n=${index} id=${player.pid} name=${player.name} value=${metricValue(player, metric)}`;
}

function formatSummary(summary) {
  return `SUMMARY count=${summary.count} goals=${summary.goals} ` +
    `assists=${summary.assists} saves=${summary.saves} mean_score=${summary.mean_score} ` +
    `median_score=${summary.median_score} p90_score=${summary.p90_score} ` +
    `outliers=${summary.outliers}`;
}

module.exports = { summarize, formatPlayer, formatRank, formatSummary };
