"use strict";

const { SECTOR_COUNT } = require("./store");

function medianEnemy(world) {
  const values = world.sectors.map((sec) => sec.enemy);
  values.sort((left, right) => left - right);
  const mid = Math.floor(values.length / 2);
  return values[mid];
}

function maxOwn(world) {
  let best = 0;
  for (const sec of world.sectors) {
    if (sec.own > best) {
      best = sec.own;
    }
  }
  return best;
}

function minEnemy(world) {
  let best = null;
  for (const sec of world.sectors) {
    if (best === null || sec.enemy < best) {
      best = sec.enemy;
    }
  }
  if (best === null) {
    return 0;
  }
  return best;
}

function battleScore(world) {
  const controlled = world.sectors.filter((s) => s.own > 0 && s.enemy === 0).length;
  const own = world.sectors.reduce((acc, s) => acc + s.own, 0);
  const enemy = world.sectors.reduce((acc, s) => acc + s.enemy, 0);
  return controlled * 100 + own * 2 + world.reserve - enemy;
}

function statsLines(world) {
  const totalOwn = world.sectors.reduce((acc, s) => acc + s.own, 0);
  const totalEnemy = world.sectors.reduce((acc, s) => acc + s.enemy, 0);
  const controlled = world.sectors.filter((s) => s.own > 0 && s.enemy === 0).length;
  const avgEnemy = Math.floor(totalEnemy / SECTOR_COUNT);
  const lines = ["STATS " + totalOwn + " " + totalEnemy + " " + controlled + " "
    + world.reserve + " " + avgEnemy + " " + medianEnemy(world) + " " + battleScore(world)];
  lines.push("STATS2 " + maxOwn(world) + " " + minEnemy(world) + " " + controlled * 2000);
  return lines;
}

module.exports = { medianEnemy, maxOwn, minEnemy, battleScore, statsLines };
