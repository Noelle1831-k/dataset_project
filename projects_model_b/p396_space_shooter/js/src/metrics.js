"use strict";

const { ACTIVE } = require("./domain");

function renderState(registry) {
  const ship = registry.ship;
  const counts = registry.counters();
  return [
    `STATE x=${ship.x} y=${ship.y} power=${ship.power} hull=${ship.hull} ` +
    `shield=${ship.shield} fuel=${ship.fuel} credits=${ship.credits} ` +
    `score=${ship.score} kills=${ship.kills} active=${counts.active}`,
  ];
}

function enemyStatistics(registry) {
  const counts = registry.counters();
  const hps = registry.ordered()
    .filter((enemy) => enemy.status === ACTIVE)
    .map((enemy) => enemy.hp)
    .sort((left, right) => left - right);
  let total = 0;
  for (const value of hps) {
    total += value;
  }
  const count = hps.length;
  const mean = count > 0 ? Math.floor(total / count) : 0;
  let median = 0;
  if (count % 2 === 1) {
    median = hps[Math.floor(count / 2)];
  } else if (count > 0) {
    median = Math.floor((hps[count / 2 - 1] + hps[count / 2]) / 2);
  }
  const maximum = count > 0 ? hps[count - 1] : 0;
  const minimum = count > 0 ? hps[0] : 0;
  const ratio = registry.spawned > 0
    ? Math.floor((registry.ship.kills * 10000) / registry.spawned) : 0;
  return {
    spawned: registry.spawned, active: counts.active, destroyed: counts.destroyed,
    kills: registry.ship.kills, score: registry.ship.score,
    credits: registry.ship.credits, fuel: registry.ship.fuel,
    mean, median, maximum, minimum, ratio,
  };
}

function renderStats(registry) {
  const data = enemyStatistics(registry);
  return [
    `STATS spawned=${data.spawned} active=${data.active} ` +
    `destroyed=${data.destroyed} kills=${data.kills} score=${data.score} ` +
    `credits=${data.credits} fuel=${data.fuel} meanhp=${data.mean} ` +
    `medianhp=${data.median} maxhp=${data.maximum} minhp=${data.minimum} ` +
    `killratio=${data.ratio}`,
  ];
}

module.exports = { renderState, enemyStatistics, renderStats };
