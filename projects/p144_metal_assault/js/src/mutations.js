"use strict";

const parser = require("./parser");
const store = require("./store");

function spawn(world, tokens) {
  if (!parser.hasArgs(tokens, 4)) {
    return parser.err("ARGS");
  }
  const eid = parser.argInt(tokens, 1);
  const hp = parser.argInt(tokens, 2);
  const threat = parser.argInt(tokens, 3);
  const armor = parser.argInt(tokens, 4);
  if (!eid.ok || !hp.ok || !threat.ok || !armor.ok) {
    return parser.err("ARGS");
  }
  if (!parser.inRange(eid.value, 1, 999) || !parser.inRange(hp.value, 1, 500)) {
    return parser.err("RANGE");
  }
  if (!parser.inRange(threat.value, 1, 100) || !parser.inRange(armor.value, 0, 50)) {
    return parser.err("RANGE");
  }
  if (store.findEnemy(world, eid.value) !== null) {
    return parser.err("DUP_ID");
  }
  world.enemies.push(store.newEnemy(eid.value, hp.value, threat.value, armor.value));
  return "OK SPAWN enemy=" + eid.value + " hp=" + hp.value + " threat=" +
    threat.value + " armor=" + armor.value;
}

function engage(world, tokens) {
  if (!parser.hasArgs(tokens, 3)) {
    return parser.err("ARGS");
  }
  const sid = parser.argInt(tokens, 1);
  const eid = parser.argInt(tokens, 2);
  const shots = parser.argInt(tokens, 3);
  if (!sid.ok || !eid.ok || !shots.ok) {
    return parser.err("ARGS");
  }
  if (!parser.inRange(shots.value, 1, store.AMMO_MAX)) {
    return parser.err("RANGE");
  }
  const soldier = store.findSoldier(world, sid.value);
  if (soldier === null) {
    return parser.err("NOT_FOUND");
  }
  const enemy = store.findEnemy(world, eid.value);
  if (enemy === null) {
    return parser.err("NOT_FOUND");
  }
  if (!enemy.alive) {
    return parser.err("DEAD");
  }
  if (shots.value > soldier.ammo) {
    return parser.err("AMMO");
  }
  let used = 0;
  let total = 0;
  let killed = false;
  while (used < shots.value) {
    if (enemy.hp <= 0) {
      break;
    }
    soldier.ammo -= 1;
    soldier.shots += 1;
    used += 1;
    const raw = soldier.tier * 10 - enemy.armor;
    let applied = raw > 0 ? raw : 1;
    if (applied > enemy.hp) {
      applied = enemy.hp;
    }
    enemy.hp -= applied;
    total += applied;
    soldier.score += applied;
    if (enemy.hp === 0) {
      enemy.alive = false;
      soldier.kills += 1;
      soldier.score += enemy.threat * 10;
      killed = true;
      break;
    }
  }
  const status = killed ? "KILLED" : "ACTIVE";
  return "OK ENGAGE soldier=" + sid.value + " enemy=" + eid.value + " shots=" + used +
    " damage=" + total + " enemy_hp=" + enemy.hp + " " + status + " ammo=" +
    soldier.ammo + " score=" + soldier.score;
}

function reload(world, tokens) {
  if (!parser.hasArgs(tokens, 2)) {
    return parser.err("ARGS");
  }
  const sid = parser.argInt(tokens, 1);
  const rounds = parser.argInt(tokens, 2);
  if (!sid.ok || !rounds.ok) {
    return parser.err("ARGS");
  }
  if (!parser.inRange(rounds.value, 1, store.AMMO_MAX)) {
    return parser.err("RANGE");
  }
  const soldier = store.findSoldier(world, sid.value);
  if (soldier === null) {
    return parser.err("NOT_FOUND");
  }
  if (soldier.ammo + rounds.value > store.AMMO_MAX) {
    return parser.err("AMMO_CAP");
  }
  const cost = rounds.value * 3;
  if (world.funds < cost) {
    return parser.err("FUNDS");
  }
  world.funds -= cost;
  soldier.ammo += rounds.value;
  return "OK RELOAD soldier=" + sid.value + " ammo=" + soldier.ammo + " funds=" + world.funds;
}

function upgrade(world, tokens) {
  if (!parser.hasArgs(tokens, 1)) {
    return parser.err("ARGS");
  }
  const sid = parser.argInt(tokens, 1);
  if (!sid.ok) {
    return parser.err("ARGS");
  }
  const soldier = store.findSoldier(world, sid.value);
  if (soldier === null) {
    return parser.err("NOT_FOUND");
  }
  if (soldier.tier >= store.MAX_TIER) {
    return parser.err("MAX_TIER");
  }
  const cost = 40 * soldier.tier;
  if (world.funds < cost) {
    return parser.err("FUNDS");
  }
  world.funds -= cost;
  soldier.tier += 1;
  return "OK UPGRADE soldier=" + sid.value + " tier=" + soldier.tier + " funds=" + world.funds;
}

module.exports = { spawn, engage, reload, upgrade };
