"use strict";

const { isAlive } = require("./domain");

function matches(hero, kind, minScore) {
  if (hero.score < minScore) {
    return false;
  }
  if (kind === "active") {
    return isAlive(hero);
  }
  if (kind === "fallen") {
    return !isAlive(hero);
  }
  return true;
}

function compareHeroes(left, right) {
  if (right.score !== left.score) {
    return right.score - left.score;
  }
  if (right.kills !== left.kills) {
    return right.kills - left.kills;
  }
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function orderHeroes(heroes) {
  return heroes.slice().sort(compareHeroes);
}

function filterHeroes(heroes, kind, minScore) {
  const chosen = [];
  for (const hero of heroes) {
    if (matches(hero, kind, minScore)) {
      chosen.push(hero);
    }
  }
  return orderHeroes(chosen);
}

function topK(heroes, limit) {
  const ordered = orderHeroes(heroes);
  return ordered.slice(0, Math.max(0, limit));
}

module.exports = { matches, compareHeroes, orderHeroes, filterHeroes, topK };
