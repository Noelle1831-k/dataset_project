"use strict";
const { ROLE_ANY } = require("./domain");

function matches(player, role, minSkill) {
  if (role !== ROLE_ANY && player.role !== role) {
    return false;
  }
  return player.skill >= minSkill;
}

function sortValue(player, key) {
  switch (key) {
    case "score": return player.score;
    case "skill": return player.skill;
    case "age": return player.age;
    case "fee": return player.fee;
    default: return player.name;
  }
}

function comparePlayers(left, right, key, order) {
  const leftValue = sortValue(left, key);
  const rightValue = sortValue(right, key);
  if (leftValue !== rightValue) {
    if (order === "asc") {
      return leftValue < rightValue ? -1 : 1;
    }
    return leftValue > rightValue ? -1 : 1;
  }
  if (left.id === right.id) return 0;
  return left.id < right.id ? -1 : 1;
}

function rankPlayers(players, key, order) {
  const ranking = players.slice();
  ranking.sort((left, right) => comparePlayers(left, right, key, order));
  return ranking;
}

function shortlist(players, role, minSkill, key, order, limit) {
  const selected = [];
  for (const player of players) {
    if (matches(player, role, minSkill)) {
      selected.push(player);
    }
  }
  let ranked = rankPlayers(selected, key, order);
  if (limit > 0 && ranked.length > limit) {
    ranked = ranked.slice(0, limit);
  }
  return ranked;
}

module.exports = { matches, sortValue, comparePlayers, rankPlayers, shortlist };
