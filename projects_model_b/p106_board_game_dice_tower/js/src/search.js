"use strict";

function containsFace(roll, face) {
  let index = 0;
  while (index < roll.values.length) {
    if (roll.values[index] === face) {
      return true;
    }
    index += 1;
  }
  return false;
}

function accepts(roll, player, minimum, maximum, face) {
  if (player !== null && roll.player !== player) {
    return false;
  }
  if (roll.total < minimum || roll.total > maximum) {
    return false;
  }
  if (face !== null && !containsFace(roll, face)) {
    return false;
  }
  return true;
}

function filterRolls(rolls, player, minimum, maximum, face) {
  return rolls
    .filter((roll) => accepts(roll, player, minimum, maximum, face))
    .sort((left, right) => left.rollId - right.rollId);
}

function rankKey(roll) {
  return [-roll.total, -roll.best, roll.rollId];
}

function compareRanked(left, right) {
  const a = rankKey(left);
  const b = rankKey(right);
  for (let index = 0; index < a.length; index += 1) {
    if (a[index] !== b[index]) {
      return a[index] < b[index] ? -1 : 1;
    }
  }
  return 0;
}

function rankRolls(rolls, top) {
  const ranked = rolls.slice().sort(compareRanked);
  return ranked.slice(0, top);
}

function lookupPlayer(rolls, player) {
  return rolls.filter((roll) => roll.player === player);
}

module.exports = { containsFace, accepts, filterRolls, rankKey, compareRanked, rankRolls, lookupPlayer };
