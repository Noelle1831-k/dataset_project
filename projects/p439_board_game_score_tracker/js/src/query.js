"use strict";

const ranking = require("./ranking");
const store = require("./store");

function queryPlayer(state, name) {
  const index = store.findPlayer(state, name);
  if (index < 0) {
    return null;
  }
  const player = state.players[index];
  const rank = ranking.rankOf(state, index);
  return (
    "OK QUERY " + player.name + " total=" + player.total +
    " plays=" + player.plays + " best=" + player.best +
    " last=" + player.last + " rank=" + rank
  );
}

function leaderboardLines(state, limit) {
  const order = ranking.topIndices(state, limit);
  const lines = ["OK RANK " + order.length];
  for (let position = 0; position < order.length; position += 1) {
    const player = state.players[order[position]];
    lines.push(
      String(position + 1) + " " + player.name + " " +
      player.total + " " + player.plays
    );
  }
  return lines;
}

module.exports = { queryPlayer, leaderboardLines };
