"use strict";

const parser = require("./parser");
const ranking = require("./ranking");
const store = require("./store");

function renderPlayer(player) {
  return (
    "PLAYER " +
    player.id +
    " " +
    player.role +
    " " +
    player.skill +
    " " +
    player.fatigue +
    " " +
    player.salary +
    " " +
    store.playerPower(player)
  );
}

function sortedById(players) {
  return players.slice().sort((left, right) => {
    if (left.id < right.id) {
      return -1;
    }
    if (left.id > right.id) {
      return 1;
    }
    return 0;
  });
}

function listing(players) {
  const lines = [];
  for (const player of sortedById(players)) {
    lines.push(renderPlayer(player));
  }
  lines.push("END " + players.length);
  return lines;
}

function cmdQuery(state, tokens) {
  if (tokens.length === 2 && tokens[1] === "all") {
    return listing(state.players);
  }
  if (tokens.length === 3 && tokens[1] === "role") {
    const role = parser.parseRole(tokens[2]);
    if (role === null) {
      return ["ERR ARG"];
    }
    const picked = state.players.filter((player) => player.role === role);
    return listing(picked);
  }
  if (tokens.length === 3 && tokens[1] === "min") {
    const floor = parser.parseArg(tokens[2], 0, 99);
    if (floor === null) {
      return ["ERR ARG"];
    }
    const picked = state.players.filter((player) => player.skill >= floor);
    return listing(picked);
  }
  if (tokens.length === 3 && tokens[1] === "top") {
    const limit = parser.parseArg(tokens[2], 1, 30);
    if (limit === null) {
      return ["ERR ARG"];
    }
    return ranking.view(state, limit);
  }
  return ["ERR ARG"];
}

function cmdState(state, tokens) {
  if (!parser.arity(tokens, 1)) {
    return ["ERR ARG"];
  }
  const used = state.players.length;
  const lines = [
    "STATE tick=" +
      state.tick +
      " budget=" +
      state.budget +
      " roster=" +
      used +
      "/" +
      state.rosterLimit +
      " points=" +
      state.points,
    "STATE record w=" +
      state.wins +
      " d=" +
      state.draws +
      " l=" +
      state.losses +
      " matches=" +
      state.matches,
  ];
  const body = listing(state.players);
  for (const row of body) {
    lines.push(row);
  }
  return lines;
}

module.exports = { renderPlayer, sortedById, listing, cmdQuery, cmdState };
