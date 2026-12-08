"use strict";

// Non-negative integer statistics and canonical report formatters.
function meanScore(players) {
  if (players.length === 0) {
    return 0;
  }
  let total = 0;
  for (const player of players) {
    total += player.score;
  }
  return Math.floor(total / players.length);
}

function medianScore(players) {
  if (players.length === 0) {
    return 0;
  }
  const scores = Array.from(players, player => player.score)
    .sort((left, right) => left - right);
  const middle = Math.floor(scores.length / 2);
  if (scores.length % 2 === 1) {
    return scores[middle];
  }
  return Math.floor((scores[middle - 1] + scores[middle]) / 2);
}

function nearestRank(values, numerator, denominator) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = Array.from(values).sort((left, right) => left - right);
  let rank = Math.floor((ordered.length * numerator + denominator - 1)
    / denominator);
  if (rank < 1) {
    rank = 1;
  }
  return ordered[rank - 1];
}

function evaluateMetrics(players) {
  const entries = Array.from(players);
  return {
    mean: () => meanScore(entries),
    median: () => medianScore(entries),
    p90: () => nearestRank(entries.map(player => player.score), 9, 10),
    topScore: () => entries.length === 0 ? 0
      : Math.max(...entries.map(player => player.score)),
  };
}

function renderPlayer(player) {
  return "REPORT id=" + player.pid + " role=" + player.role + " hp="
    + player.hp + " max=" + player.maxHp + " atk=" + player.atk + " def="
    + player.def + " item=" + player.item + " score=" + player.score
    + " wins=" + player.wins + " losses=" + player.losses + " kos="
    + player.kos;
}

function renderRow(index, player) {
  return "ROW pos=" + index + " id=" + player.pid + " role=" + player.role
    + " hp=" + player.hp + " score=" + player.score + " kos=" + player.kos
    + " item=" + player.item;
}

function renderRank(index, player) {
  return "RANK rank=" + index + " id=" + player.pid + " score="
    + player.score + " kos=" + player.kos + " wins=" + player.wins
    + " losses=" + player.losses;
}

module.exports = { meanScore, medianScore, nearestRank, evaluateMetrics,
  renderPlayer, renderRow, renderRank };
