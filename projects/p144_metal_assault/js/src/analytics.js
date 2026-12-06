"use strict";

const store = require("./store");

function scoreValues(world) {
  const values = [];
  for (let i = 0; i < world.soldiers.length; i += 1) {
    values.push(world.soldiers[i].score);
  }
  return values;
}

function meanOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function medianOf(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  return ordered[Math.floor(ordered.length / 2)];
}

function maxOf(values) {
  if (values.length === 0) {
    return 0;
  }
  let best = values[0];
  for (let i = 1; i < values.length; i += 1) {
    if (values[i] > best) {
      best = values[i];
    }
  }
  return best;
}

function ammoTotal(world) {
  let total = 0;
  for (let i = 0; i < world.soldiers.length; i += 1) {
    total += world.soldiers[i].ammo;
  }
  return total;
}

function statsReport(world) {
  const living = store.livingEnemies(world);
  const values = scoreValues(world);
  const kills = store.squadKills(world);
  const score = store.squadScore(world);
  return "STATS soldiers=" + world.soldiers.length + " enemies_alive=" + living.length +
    " enemies_total=" + world.enemies.length + " kills=" + kills +
    " score_total=" + score + " score_mean=" + meanOf(values) +
    " score_median=" + medianOf(values) + " score_max=" + maxOf(values) +
    " funds=" + world.funds + " ammo_total=" + ammoTotal(world);
}

module.exports = { scoreValues, meanOf, medianOf, maxOf, ammoTotal, statsReport };
