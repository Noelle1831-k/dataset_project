"use strict";

const { MAX_ENEMY, MAX_GOLD } = require("./store");
const { inRange, clamp } = require("./parser");
const history = require("./history");

function recruit(world, n) {
  if (!inRange(n, 1, 10000)) {
    return "ERR RANGE";
  }
  const costGold = n * 5;
  const costSupply = n * 2;
  if (costGold > world.gold) {
    return "ERR GOLD";
  }
  if (costSupply > world.supply) {
    return "ERR SUPPLY";
  }
  history.record(world);
  world.gold -= costGold;
  world.supply -= costSupply;
  world.reserve += n;
  return "OK RECRUIT " + n + " " + world.reserve + " " + world.gold + " " + world.supply;
}

function deploy(world, sid, troops) {
  if (!inRange(sid, 1, 5)) {
    return "ERR SECTOR";
  }
  const sec = world.sectors[sid - 1];
  if (sec === undefined) {
    return "ERR SECTOR";
  }
  if (!inRange(troops, 1, 10000)) {
    return "ERR RANGE";
  }
  if (troops > world.reserve) {
    return "ERR RESERVE";
  }
  history.record(world);
  sec.own = sec.own + troops;
  world.reserve = world.reserve - troops;
  return "OK DEPLOY " + sid + " " + troops + " " + sec.own + " " + world.reserve;
}

function resolveSector(sec) {
  if (sec.own <= 0) {
    if (sec.enemy > 0) {
      sec.enemy = clamp(sec.enemy + 4, 0, MAX_ENEMY);
    }
    return;
  }
  if (sec.enemy <= 0) {
    return;
  }
  let lossOwn = Math.floor((sec.enemy + 3) / 4);
  let lossEnemy = Math.floor((sec.own * 2 + 2) / 3);
  if (lossOwn > sec.own) {
    lossOwn = sec.own;
  }
  if (lossEnemy > sec.enemy) {
    lossEnemy = sec.enemy;
  }
  sec.own = sec.own - lossOwn;
  sec.enemy = sec.enemy - lossEnemy;
}

function applyUpkeep(world) {
  let own = 0;
  for (const sec of world.sectors) {
    own += sec.own;
  }
  const need = Math.floor((own + 9) / 10);
  if (need > world.supply) {
    world.supply = 0;
    for (const sec of world.sectors) {
      if (sec.own > 0) {
        sec.own = sec.own - 1;
      }
    }
    return;
  }
  world.supply = world.supply - need;
}

function step(world) {
  if (world.turn >= world.turnLimit) {
    return "ERR NO_TURNS";
  }
  history.record(world);
  world.turn = world.turn + 1;
  for (const sec of world.sectors) {
    resolveSector(sec);
  }
  applyUpkeep(world);
  const controlled = world.sectors.filter((s) => s.own > 0 && s.enemy === 0).length;
  world.gold = clamp(world.gold + controlled * 15, 0, MAX_GOLD);
  return "OK STEP " + world.turn + " " + controlled + " " + world.reserve + " "
    + world.gold + " " + world.supply + " " + world.sectors.reduce((acc, s) => acc + s.own, 0);
}

module.exports = { recruit, deploy, resolveSector, applyUpkeep, step };
