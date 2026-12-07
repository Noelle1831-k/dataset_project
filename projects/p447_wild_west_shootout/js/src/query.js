"use strict";

const { toInt } = require("./parser");

function living(game) {
  const result = [];
  for (const fighter of game.fighters) {
    if (fighter.hp > 0) {
      result.push(fighter);
    }
  }
  return result;
}

function filtered(game, role) {
  const pool = living(game);
  if (role === undefined || role === null) {
    return pool;
  }
  const selected = [];
  for (const fighter of pool) {
    if (fighter.role === role) {
      selected.push(fighter);
    }
  }
  return selected;
}

function roleCounts(game) {
  let cowboys = 0;
  let outlaws = 0;
  let civilians = 0;
  for (const fighter of living(game)) {
    if (fighter.role === "COWBOY") {
      cowboys += 1;
    } else if (fighter.role === "OUTLAW") {
      outlaws += 1;
    } else if (fighter.role === "CIVILIAN") {
      civilians += 1;
    }
  }
  return [cowboys, outlaws, civilians];
}

function totalHp(game) {
  let total = 0;
  for (const fighter of living(game)) {
    total += fighter.hp;
  }
  return total;
}

function parseLimit(text) {
  return toInt(text);
}

module.exports = { living, filtered, roleCounts, totalHp, parseLimit };
