"use strict";

const { expectArity, parseInteger, decodeGame, decodeLimit } = require("./lexer");

// Predicate scans, multi-key ordering and top-K leaderboards.

function compareRanking(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.name !== right.name) {
    return left.name < right.name ? -1 : 1;
  }
  return left.pid - right.pid;
}

function filterPlayers(registry, tokens) {
  expectArity(tokens, 3, 3);
  const game = decodeGame(tokens[1]);
  const floor = parseInteger(tokens[2], -10000, 10000, "min_score");
  const rows = registry.gamePlayers(game).filter((player) => player.score >= floor);
  rows.sort(compareRanking);
  const lines = [`OK FILTER game=${game} min_score=${floor} count=${rows.length}`];
  for (const player of rows) {
    lines.push(`ROW id=${player.pid} name=${player.name} score=${player.score} plays=${player.plays}`);
  }
  return lines;
}

function leaderboard(registry, tokens) {
  expectArity(tokens, 3, 3);
  const game = decodeGame(tokens[1]);
  const depth = decodeLimit(tokens[2], 1, 50, "k");
  const rows = registry.gamePlayers(game).sort(compareRanking).slice(0, depth);
  const lines = [`OK LEADERBOARD game=${game} top=${depth} count=${rows.length}`];
  rows.forEach((player, index) => {
    lines.push(`RANK pos=${index + 1} id=${player.pid} score=${player.score} plays=${player.plays}`);
  });
  return lines;
}

function bestOf(registry, game) {
  const rows = registry.gamePlayers(game);
  if (rows.length === 0) {
    return null;
  }
  return rows.slice().sort(compareRanking)[0];
}

function scanRange(registry, game, low, high) {
  let count = 0;
  for (const player of registry.gamePlayers(game)) {
    if (player.score < low || player.score > high) {
      continue;
    }
    count += 1;
  }
  return count;
}

module.exports = { compareRanking, filterPlayers, leaderboard, bestOf, scanRange };
