const { sortPlayers } = require("./ranking");

function allRanked(state) {
  return sortPlayers(state.playerList());
}

function scoreAtLeast(state, minimum) {
  const selected = state.playerList().filter((player) => player.score >= minimum);
  return sortPlayers(selected);
}

function topRanked(state, amount) {
  const ordered = sortPlayers(state.playerList());
  const limit = Math.min(amount, ordered.length);
  return ordered.slice(0, limit);
}

function findPlayer(state, pid) {
  const player = state.find(pid);
  return player === undefined ? null : player;
}

function formatRow(player) {
  return "P " + player.pid + " " + player.pos + " " + player.energy + " " +
    player.score + " " + player.laps + " " + player.moves;
}

module.exports = { allRanked, scoreAtLeast, topRanked, findPlayer, formatRow };
