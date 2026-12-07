"use strict";

const { sortedEntities } = require("./store");

function threatScore(entity) {
  return entity.hp * entity.atk + entity.gold;
}

function compareRank(left, right) {
  const leftScore = threatScore(left);
  const rightScore = threatScore(right);
  if (leftScore > rightScore) {
    return -1;
  }
  if (leftScore < rightScore) {
    return 1;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function topMonsters(game, amount) {
  const living = sortedEntities(game, "M", true);
  const ordered = living.sort(compareRank).slice(0, amount);
  const lines = [];
  let position = 1;
  for (const monster of ordered) {
    lines.push("RANK " + position + " " + monster.id + " " +
      threatScore(monster));
    position += 1;
  }
  lines.push("END " + ordered.length);
  return lines;
}

module.exports = { threatScore, compareRank, topMonsters };
