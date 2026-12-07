"use strict";

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function computeDamage(attacker, target, weapon) {
  const spec = store.WEAPONS[weapon];
  const raw = Math.floor((attacker.atk * spec.mult) / 10000);
  let dmg = raw - target.defense;
  if (dmg < 1) {
    dmg = 1;
  }
  return { dmg: dmg, cost: spec.cost };
}

function applyHit(attacker, target, dmg) {
  const before = target.hp;
  target.hp = before - dmg;
  if (target.hp < 0) {
    target.hp = 0;
  }
  const applied = before - target.hp;
  let gain = applied * 10;
  let killed = false;
  if (target.hp === 0 && target.alive) {
    target.alive = false;
    attacker.kills += 1;
    gain += 500;
    killed = true;
  }
  attacker.score += gain;
  return { applied: applied, gain: gain, killed: killed };
}

function cmdInit(world, seed, count) {
  if (!parser.inRange(seed, 0, 1000000000) || !parser.inRange(count, 1, 64)) {
    return "ERR RANGE";
  }
  let state = seed;
  world.clear();
  world.add(new store.Fighter("p1", 120, 18, 4));
  let index = 1;
  while (index <= count) {
    state = (state * 1103 + 12345) % 1000003;
    const hp = 40 + (state % 41);
    state = (state * 1103 + 12345) % 1000003;
    const atk = 8 + (state % 10);
    state = (state * 1103 + 12345) % 1000003;
    const defense = state % 5;
    world.add(new store.Fighter("e" + index, hp, atk, defense));
    index += 1;
  }
  return "OK INIT " + count;
}

function cmdAdd(world, fid, hp, atk, defense) {
  if (!parser.validId(fid)) {
    return "ERR ID";
  }
  if (!parser.inRange(hp, 1, 100000) || !parser.inRange(atk, 1, 100000)) {
    return "ERR RANGE";
  }
  if (!parser.inRange(defense, 0, 100000)) {
    return "ERR RANGE";
  }
  if (world.find(fid) !== undefined) {
    return "ERR ID";
  }
  if (world.fighters.length >= store.MAX_FIGHTERS) {
    return "ERR FULL";
  }
  history.push(world);
  world.add(new store.Fighter(fid, hp, atk, defense));
  return "OK ADD " + fid;
}

function cmdAct(world, attackerId, targetId, weapon) {
  if (!Object.prototype.hasOwnProperty.call(store.WEAPONS, weapon)) {
    return "ERR WEAPON";
  }
  const attacker = world.find(attackerId);
  const target = world.find(targetId);
  if (attacker === undefined || target === undefined) {
    return "ERR ID";
  }
  if (attackerId === targetId) {
    return "ERR SAME";
  }
  if (!attacker.alive || !target.alive) {
    return "ERR DEAD";
  }
  const plan = computeDamage(attacker, target, weapon);
  if (attacker.energy < plan.cost) {
    return "ERR ENERGY";
  }
  history.push(world);
  attacker.energy -= plan.cost;
  const result = applyHit(attacker, target, plan.dmg);
  if (result.killed && attacker.fid === "p1") {
    world.points += 12;
  }
  return "OK ACT " + result.applied + " " + target.hp + " " + result.gain;
}

function cmdStep(world, ticks) {
  if (!parser.inRange(ticks, 1, 200)) {
    return "ERR RANGE";
  }
  history.push(world);
  const player = world.find("p1");
  let tick = 0;
  while (tick < ticks) {
    for (let index = 0; index < world.fighters.length; index += 1) {
      const fighter = world.fighters[index];
      if (fighter.alive) {
        fighter.energy += 15;
        if (fighter.energy > 100) {
          fighter.energy = 100;
        }
      }
    }
    if (player === undefined || !player.alive) {
      tick += 1;
      continue;
    }
    for (let index = 0; index < world.fighters.length; index += 1) {
      const fighter = world.fighters[index];
      if (fighter.fid === "p1" || !fighter.alive) {
        continue;
      }
      if (fighter.energy < 10) {
        continue;
      }
      fighter.energy -= 10;
      let dmg = fighter.atk - player.defense;
      if (dmg < 1) {
        dmg = 1;
      }
      const result = applyHit(fighter, player, dmg);
      if (result.killed) {
        break;
      }
    }
    tick += 1;
  }
  const hp = player === undefined ? 0 : player.hp;
  return "OK STEP " + ticks + " " + hp;
}

function cmdUnlock(world, weapon) {
  if (!Object.prototype.hasOwnProperty.call(store.WEAPONS, weapon)) {
    return "ERR WEAPON";
  }
  if (world.owns(weapon)) {
    return "ERR OWNED";
  }
  const cost = store.WEAPONS[weapon].unlock;
  if (world.points < cost) {
    return "ERR POINTS";
  }
  history.push(world);
  world.points -= cost;
  world.unlocked.push(weapon);
  return "OK UNLOCK " + weapon + " " + world.points;
}

module.exports = { computeDamage, applyHit, cmdInit, cmdAdd, cmdAct, cmdStep, cmdUnlock };
