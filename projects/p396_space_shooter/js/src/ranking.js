"use strict";

const { err, inRange, parseInteger } = require("./parser");
const { aliveEnemies, threat } = require("./store");

function compareEnemies(a, b) {
  const ta = threat(a);
  const tb = threat(b);
  if (ta !== tb) {
    return tb - ta;
  }
  if (a.bounty !== b.bounty) {
    return b.bounty - a.bounty;
  }
  if (a.id < b.id) {
    return -1;
  }
  if (a.id > b.id) {
    return 1;
  }
  return 0;
}

function handleRank(game, tokens) {
  if (tokens.length !== 2) {
    return [err("ARGS")];
  }
  const k = parseInteger(tokens[1]);
  if (!inRange(k, 1, 50)) {
    return [err("RANGE")];
  }
  const rows = aliveEnemies(game).sort(compareEnemies);
  let shown = rows.length;
  if (k < shown) {
    shown = k;
  }
  const lines = ["OK RANK " + shown];
  let position = 0;
  while (position < shown) {
    const enemy = rows[position];
    lines.push((position + 1) + " " + enemy.id + " " + threat(enemy));
    position += 1;
  }
  return lines;
}

module.exports = { handleRank };
