"use strict";

const parser = require("./parser");
const store = require("./store");

function playerStateLine(player) {
  return "STATE " + player.id + " " + player.pos + " " + player.res + " " + player.score;
}

function cmdQuery(state, tokens) {
  if (tokens.length !== 2) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  const pid = tokens[1];
  if (!parser.isIdentifier(pid)) {
    return ["ERR ARG"];
  }
  const player = store.getPlayer(state, pid);
  if (player === null) {
    return ["ERR NOTFOUND"];
  }
  return [playerStateLine(player)];
}

function boardLine(state) {
  const parts = ["CELLS", String(state.n)];
  for (let index = 0; index < state.n; index += 1) {
    parts.push(String(state.cells[index]));
  }
  return parts.join(" ");
}

function cmdCells(state, tokens) {
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  if (!store.isReady(state)) {
    return ["ERR NOBOARD"];
  }
  return [boardLine(state)];
}

function cellAt(state, pos) {
  if (!store.inBounds(state, pos)) {
    return 0;
  }
  return state.cells[pos];
}

function activePlayers(state) {
  const ids = store.sortedIds(state);
  const rows = [];
  for (let index = 0; index < ids.length; index += 1) {
    rows.push(state.players.get(ids[index]));
  }
  return rows;
}

module.exports = {
  playerStateLine,
  cmdQuery,
  boardLine,
  cmdCells,
  cellAt,
  activePlayers,
};
