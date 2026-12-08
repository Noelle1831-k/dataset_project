"use strict";

const { projection } = require("./domain");

function scoreStatistics(values) {
  if (values.length === 0) {
    return {
      count: 0, mean: 0, median: 0, p90: 0,
      min: 0, max: 0, outliers: 0
    };
  }
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  ordered.forEach((score) => {
    total += score;
  });
  const count = ordered.length;
  const mean = Math.floor(total / count);
  const middle = Math.floor(count / 2);
  const median = count % 2 === 1
    ? ordered[middle]
    : Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
  const p90Index = Math.floor((9 * count + 9) / 10) - 1;
  let outliers = 0;
  ordered.forEach((score) => {
    if (score > mean + 250) {
      outliers += 1;
    }
  });
  return {
    count, mean, median, p90: ordered[p90Index],
    min: ordered[0], max: ordered[ordered.length - 1], outliers
  };
}

function formatStats(gameCode, playerCount, values) {
  const stats = scoreStatistics(values);
  return `STATS ${gameCode} players=${playerCount} matches=${stats.count} ` +
    `mean=${stats.mean} median=${stats.median} p90=${stats.p90} ` +
    `min=${stats.min} max=${stats.max} outliers=${stats.outliers}`;
}

function formatInspect(player) {
  const average = player.matches > 0
    ? Math.floor(player.total / player.matches)
    : 0;
  return `INSPECT ${player.playerId} game=${player.gameCode} ` +
    `skill=${player.skillBp} strategy=${player.strategy} ` +
    `matches=${player.matches} avg=${average} best=${player.best} ` +
    `predict=${projection(player, 4)}`;
}

function formatRollback(requested, remaining) {
  return `OK ROLLBACK ${requested} actions=${remaining}`;
}

module.exports = { scoreStatistics, formatStats, formatInspect, formatRollback };
