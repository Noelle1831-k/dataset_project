"use strict";

const { aliveEntities, threatOf } = require("./store");
const { topEntity } = require("./ranking");

function totals(world) {
  const alive = aliveEntities(world);
  let totalHp = 0;
  for (let i = 0; i < alive.length; i += 1) {
    totalHp += alive[i].hp;
  }
  return [alive.length, totalHp];
}

function averageHp(world) {
  const [count, totalHp] = totals(world);
  if (count === 0) {
    return 0;
  }
  return Math.floor(totalHp / count);
}

function stats(world) {
  const [count, totalHp] = totals(world);
  const leader = topEntity(world);
  const leaderId = leader !== null ? leader.ident : "none";
  const line = "STATS " + count + " " + world.defeated + " " + totalHp + " " +
    averageHp(world) + " " + leaderId + " " + world.damage + " " + world.hits + " " +
    world.energy + " " + world.score;
  return [line];
}

module.exports = { totals, averageHp, stats };
