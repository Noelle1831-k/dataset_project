"use strict";

const { ACTIVE, DOWN, playerScore } = require("./domain");

const SORTS = Object.freeze(["score", "wins", "damage", "id"]);

function matches(player, team, status) {
  if (team !== "all" && player.team !== team) {
    return false;
  }
  if (status === "active" && player.status !== ACTIVE) {
    return false;
  }
  if (status === "down" && player.status !== DOWN) {
    return false;
  }
  return true;
}

function sortKey(player, mode) {
  if (mode === "wins") {
    return [-player.wins, -playerScore(player), -player.damage, player.pid];
  }
  if (mode === "damage") {
    return [-player.damage, -playerScore(player), -player.wins, player.pid];
  }
  if (mode === "id") {
    return [player.pid];
  }
  return [-playerScore(player), -player.wins, -player.damage, player.pid];
}

function compareText(left, right) {
  const a = Array.from(left);
  const b = Array.from(right);
  const shared = Math.min(a.length, b.length);
  for (let index = 0; index < shared; index += 1) {
    const ac = a[index].codePointAt(0);
    const bc = b[index].codePointAt(0);
    if (ac !== bc) {
      return ac < bc ? -1 : 1;
    }
  }
  return a.length === b.length ? 0 : (a.length < b.length ? -1 : 1);
}

function compareSortKeys(left, right) {
  for (let index = 0; index < left.length; index += 1) {
    if (left[index] === right[index]) {
      continue;
    }
    if (typeof left[index] === "string") {
      return compareText(left[index], right[index]);
    }
    return left[index] < right[index] ? -1 : 1;
  }
  return 0;
}

function rankPlayers(players, team, status, mode, limit) {
  const eligible = players.filter((player) => matches(player, team, status));
  const ordered = eligible
    .slice()
    .sort((left, right) => compareSortKeys(sortKey(left, mode), sortKey(right, mode)));
  return ordered.slice(0, limit);
}

module.exports = {
  SORTS,
  compareSortKeys,
  compareText,
  matches,
  rankPlayers,
  sortKey,
};
