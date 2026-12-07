"use strict";

const storeApi = require("./store");

function parseRange(tokens) {
  if (tokens.length !== 2) {
    return null;
  }
  const low = tokens[0];
  const high = tokens[1];
  if (low < 0 || high < 0 || low > 1000 || high > 1000) {
    return null;
  }
  if (low > high) {
    return null;
  }
  return [low, high];
}

function sortByPid(players) {
  return players.slice().sort(function (left, right) {
    if (left.pid < right.pid) {
      return -1;
    } else if (left.pid > right.pid) {
      return 1;
    }
    return 0;
  });
}

function matchesSkill(player, low, high) {
  return player.skill >= low && player.skill <= high;
}

function filterBySkill(store, low, high) {
  const hits = [];
  for (const player of store.players) {
    if (matchesSkill(player, low, high)) {
      hits.push(player);
    }
  }
  return sortByPid(hits);
}

function findPlayers(store, low, high) {
  return filterBySkill(store, low, high);
}

function queryPlayer(store, pid) {
  return storeApi.findPlayer(store, pid);
}

function formatPlayerLine(player) {
  return [
    "PLAYER",
    String(player.pid),
    player.name,
    String(player.skill),
    String(player.form),
    String(player.exp),
    player.strategy,
    String(player.games),
  ].join(" ");
}

function renderMatches(players) {
  const lines = [];
  for (const player of players) {
    lines.push(formatPlayerLine(player));
  }
  lines.push("FIND count=" + String(players.length));
  return lines;
}

module.exports = {
  parseRange,
  sortByPid,
  matchesSkill,
  filterBySkill,
  findPlayers,
  queryPlayer,
  formatPlayerLine,
  renderMatches,
};
