"use strict";

const { projection } = require("./domain");

function rangeScores(registry, gameCode, low, high) {
  const lower = low === undefined ? 0 : low;
  const upper = high === undefined ? 1000 : high;
  return registry.scoresFor(gameCode).filter((score) => {
    return score >= lower && score <= upper;
  });
}

function rankPlayers(registry, gameCode) {
  const ranking = registry.playersForGame(gameCode).map((player) => {
    return { id: player.playerId, score: projection(player, 4) };
  });
  ranking.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return left.id < right.id ? -1 : (left.id > right.id ? 1 : 0);
  });
  return ranking;
}

function topK(ranking, limit) {
  return limit < 1 ? [] : ranking.slice(0, limit);
}

function buildLeaderboard(registry, gameCode, limit) {
  const selected = topK(rankPlayers(registry, gameCode), limit);
  const lines = [`LEADERBOARD ${gameCode} ${selected.length}`];
  selected.forEach((entry, index) => {
    lines.push(`RANK ${index + 1} ${entry.id} ${entry.score}`);
  });
  return lines;
}

module.exports = { rangeScores, rankPlayers, topK, buildLeaderboard };
