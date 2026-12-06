"use strict";

const parser = require("./parser");
const store = require("./store");

const RANK_MAX = 50;

function threat(enemy) {
  return 2 * enemy.hp + enemy.value;
}

function better(left, right) {
  const leftThreat = threat(left);
  const rightThreat = threat(right);
  if (leftThreat !== rightThreat) {
    return leftThreat > rightThreat;
  }
  return left.id < right.id;
}

function order(enemies) {
  const ranked = [];
  for (let i = 0; i < enemies.length; i += 1) {
    const enemy = enemies[i];
    let pos = ranked.length;
    ranked.push(enemy);
    while (pos > 0 && better(ranked[pos], ranked[pos - 1])) {
      const swap = ranked[pos];
      ranked[pos] = ranked[pos - 1];
      ranked[pos - 1] = swap;
      pos -= 1;
    }
  }
  return ranked;
}

function opRank(state, args) {
  if (state.width === 0) {
    return parser.fail("NO_INIT");
  }
  if (args.length !== 1) {
    return parser.fail("ARGS");
  }
  const limit = parser.boundedUint(args[0], 0, RANK_MAX);
  if (limit === null) {
    return parser.fail("DOMAIN");
  }
  const ranked = order(store.aliveEnemies(state));
  const shown = ranked.slice(0, limit);
  const lines = ["RANK " + shown.length];
  let index = 0;
  while (index < shown.length) {
    const enemy = shown[index];
    lines.push("R " + (index + 1) + " " + enemy.id + " " + threat(enemy));
    index += 1;
  }
  return lines.join("\n");
}

module.exports = { RANK_MAX, threat, better, order, opRank };
