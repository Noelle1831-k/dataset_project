"use strict";

const parser = require("./parser");

function weightedValue(player) {
  return Math.floor((player.skill * 3 + player.form * 2 + player.exp * 1) / 10);
}

function biasOf(player) {
  if (player.games <= 0) {
    return 0;
  }
  const raw = parser.truncDiv(player.residual, player.games);
  return parser.clamp(raw, -100, 100);
}

function predictScore(player, gtype, count) {
  let score = parser.gameBase(gtype) + weightedValue(player);
  score += parser.strategyBonus(player.strategy);
  score += biasOf(player);
  if (count > 2) {
    score -= 20 * (count - 2);
  }
  return parser.clamp(score, 0, 1000);
}

function compareRank(left, right) {
  if (left.score > right.score) {
    return -1;
  } else if (left.score < right.score) {
    return 1;
  }
  if (left.player.pid < right.player.pid) {
    return -1;
  } else if (left.player.pid > right.player.pid) {
    return 1;
  }
  return 0;
}

function rankPlayers(players, gtype, count) {
  const scored = [];
  for (const player of players) {
    scored.push({ player: player, score: predictScore(player, gtype, count) });
  }
  scored.sort(compareRank);
  return scored;
}

function renderRanking(scored, gtype) {
  const lines = [];
  let rank = 1;
  for (const entry of scored) {
    const player = entry.player;
    lines.push(
      "RANK " + String(rank) + " " + String(player.pid) + " " + player.name + " " + String(entry.score)
    );
    rank += 1;
  }
  lines.push("PREDICT count=" + String(scored.length) + " type=" + gtype);
  return lines;
}

function bestPlayer(store, gtype) {
  if (store.players.length === 0) {
    return 0;
  }
  const scored = rankPlayers(store.players, gtype, store.players.length);
  return scored[0].player.pid;
}

module.exports = { weightedValue, biasOf, predictScore, rankPlayers, renderRanking, bestPlayer };
