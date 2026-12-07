"use strict";

const { err } = require("./parser");
const { aliveEnemies } = require("./store");

function medianHp(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const mid = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function handleStats(game, tokens) {
  if (tokens.length !== 1) {
    return [err("ARGS")];
  }
  const alive = aliveEnemies(game);
  const count = alive.length;
  let total = 0;
  const hps = [];
  for (const enemy of alive) {
    total += enemy.hp;
    hps.push(enemy.hp);
  }
  let mean = 0;
  if (count > 0) {
    mean = Math.floor(total / count);
  }
  const median = medianHp(hps);
  const destroyed = game.enemies.length - count;
  return ["OK STATS level=" + game.level + " alive=" + count + " destroyed=" +
    destroyed + " shots=" + game.shots + " kills=" + game.kills +
    " credits=" + game.credits + " hp=" + game.hp + " maxhp=" + game.max_hp +
    " meanhp=" + mean + " medhp=" + median];
}

module.exports = { medianHp, handleStats };
