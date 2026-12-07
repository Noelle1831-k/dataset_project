// Aggregate statistics: totals, integer mean/median and extremes.
const ranking = require("./ranking");
const mutations = require("./mutations");
const query = require("./query");

function meanScore(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total / count);
}

function medianScore(players) {
  if (players.length === 0) {
    return 0;
  }
  const scored = query.filterByScore(players, 0);
  const values = scored.map((player) => player.score).sort((a, b) => a - b);
  const size = values.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return values[mid];
  }
  return Math.floor((values[mid - 1] + values[mid]) / 2);
}

function scoreExtremes(players) {
  if (players.length === 0) {
    return { high: 0, low: 0 };
  }
  let best = players[0];
  for (let i = 0; i < players.length; i += 1) {
    best = ranking.upsertBest([best], players[i]);
  }
  const ordered = ranking.rankPlayers(players);
  return { high: best.score, low: ordered[ordered.length - 1].score };
}

function buildStats(game) {
  const players = game.players;
  const count = players.length;
  const total = mutations.totalScore(players);
  const extremes = scoreExtremes(players);
  const mean = meanScore(total, count);
  const median = medianScore(players);
  return {
    count,
    rolls: game.rolls.length,
    total,
    high: extremes.high,
    low: extremes.low,
    mean,
    median,
  };
}

function statsLine(game) {
  const s = buildStats(game);
  return "OK STATS " + s.count + " " + s.rolls + " " + s.total + " " +
    s.high + " " + s.low + " " + s.mean + " " + s.median;
}

module.exports = { meanScore, medianScore, scoreExtremes, buildStats, statsLine };
