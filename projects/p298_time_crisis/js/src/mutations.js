"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

const MAX_ENEMY_HP = 9999;
const MAX_THREAT = 999;

function intArg(tok, low, high) {
  const parsed = parser.parseInteger(tok);
  if (!parsed.ok) {
    return { value: 0, err: "ERR ARG_TYPE" };
  }
  if (parsed.value < low || parsed.value > high) {
    return { value: 0, err: "ERR ARG_RANGE" };
  }
  return { value: parsed.value, err: "" };
}

function cmdInit(state, args) {
  if (args.length !== 4) {
    return "ERR ARG_COUNT";
  }
  let arg = intArg(args[0], 1, store.MAX_HP);
  if (arg.err !== "") {
    return arg.err;
  }
  const hp = arg.value;
  arg = intArg(args[1], 1, store.MAX_AMMO);
  if (arg.err !== "") {
    return arg.err;
  }
  const ammo = arg.value;
  arg = intArg(args[2], 0, store.MAX_ARMOR);
  if (arg.err !== "") {
    return arg.err;
  }
  const armor = arg.value;
  const weapon = parser.tokenUpper(args[3]);
  if (store.WEAPON_STATS[weapon] === undefined) {
    return "ERR ARG_TYPE";
  }
  state.init = true;
  state.hp = hp;
  state.maxHp = hp;
  state.ammo = ammo;
  state.ammoCap = ammo;
  state.armor = armor;
  state.weapon = weapon;
  state.cover = 0;
  state.tick = 0;
  state.score = 0;
  state.kills = 0;
  state.shots = 0;
  state.status = "ACTIVE";
  state.enemies = [];
  state.history.length = 0;
  return "OK INIT hp=" + hp + " ammo=" + ammo + " armor=" + armor + " weapon=" + weapon;
}

function cmdSpawn(state, args) {
  if (args.length !== 4) {
    return "ERR ARG_COUNT";
  }
  const eid = args[0];
  if (!parser.validId(eid)) {
    return "ERR BAD_ID";
  }
  const etype = parser.tokenUpper(args[1]);
  if (store.TYPE_STATS[etype] === undefined) {
    return "ERR ARG_TYPE";
  }
  let arg = intArg(args[2], 1, MAX_ENEMY_HP);
  if (arg.err !== "") {
    return arg.err;
  }
  const hp = arg.value;
  arg = intArg(args[3], 0, MAX_THREAT);
  if (arg.err !== "") {
    return arg.err;
  }
  const threat = arg.value;
  if (store.findEnemy(state, eid) !== null) {
    return "ERR DUP_ID";
  }
  if (!store.canSpawn(state)) {
    return "ERR CAPACITY";
  }
  history.pushHistory(state, "SPAWN");
  state.enemies.push({
    id: eid,
    etype,
    hp,
    maxHp: hp,
    threat,
    alive: true,
    spawned: state.tick,
    order: state.enemies.length,
  });
  return "OK SPAWN id=" + eid + " type=" + etype + " hp=" + hp + " threat=" +
    threat + " active=" + store.aliveCount(state);
}

function cmdEngage(state, args) {
  if (args.length !== 1) {
    return "ERR ARG_COUNT";
  }
  if (!parser.validId(args[0])) {
    return "ERR BAD_ID";
  }
  if (state.status !== "ACTIVE") {
    return "ERR AGENT_DOWN";
  }
  const enemy = store.findEnemy(state, args[0]);
  if (enemy === null) {
    return "ERR NO_TARGET";
  }
  if (!enemy.alive) {
    return "ERR DEAD_TARGET";
  }
  const weapon = store.WEAPON_STATS[state.weapon];
  if (state.ammo < weapon.cost) {
    return "ERR NO_AMMO";
  }
  history.pushHistory(state, "ENGAGE");
  const damage = weapon.power + store.TYPE_STATS[enemy.etype].weak;
  state.ammo -= weapon.cost;
  state.shots += 1;
  state.score += Math.floor(damage / 5);
  enemy.hp -= damage;
  let killed = 0;
  if (enemy.hp <= 0) {
    enemy.hp = 0;
    enemy.alive = false;
    killed = 1;
    state.kills += 1;
    state.score += store.TYPE_STATS[enemy.etype].reward;
  }
  return "OK ENGAGE id=" + enemy.id + " dmg=" + damage + " hp=" + enemy.hp +
    " killed=" + killed + " score=" + state.score + " ammo=" + state.ammo;
}

function cmdCover(state, args) {
  if (args.length !== 1) {
    return "ERR ARG_COUNT";
  }
  if (state.status !== "ACTIVE") {
    return "ERR AGENT_DOWN";
  }
  const stance = parser.tokenUpper(args[0]);
  let value;
  if (stance === "ON") {
    value = 1;
  } else if (stance === "OFF") {
    value = 0;
  } else if (stance === "TOGGLE") {
    value = 1 - state.cover;
  } else {
    return "ERR BAD_STANCE";
  }
  history.pushHistory(state, "COVER");
  state.cover = value;
  return "OK COVER cover=" + value;
}

function cmdStep(state, args) {
  if (args.length !== 1) {
    return "ERR ARG_COUNT";
  }
  const arg = intArg(args[0], 1, store.MAX_TICKS);
  if (arg.err !== "") {
    return arg.err;
  }
  if (state.status !== "ACTIVE") {
    return "ERR AGENT_DOWN";
  }
  history.pushHistory(state, "STEP");
  const ticks = arg.value;
  let done = 0;
  while (done < ticks) {
    state.tick += 1;
    done += 1;
    if (state.cover === 1 && state.ammo < state.ammoCap) {
      state.ammo += 1;
    }
    let raw = store.totalThreat(state);
    if (state.cover === 1) {
      raw = Math.floor((raw * 6) / 10);
    }
    let absorbed = state.armor;
    if (absorbed > raw) {
      absorbed = raw;
    }
    state.armor -= absorbed;
    state.hp -= raw - absorbed;
    if (state.hp <= 0) {
      state.hp = 0;
      state.status = "DOWN";
      break;
    }
  }
  return "OK STEP ticks=" + done + " hp=" + state.hp + " armor=" + state.armor +
    " ammo=" + state.ammo + " tick=" + state.tick + " status=" + state.status;
}

function cmdDespawn(state, args) {
  if (args.length !== 1) {
    return "ERR ARG_COUNT";
  }
  if (!parser.validId(args[0])) {
    return "ERR BAD_ID";
  }
  if (store.findEnemy(state, args[0]) === null) {
    return "ERR NO_TARGET";
  }
  history.pushHistory(state, "DESPAWN");
  const index = store.findIndex(state, args[0]);
  state.enemies.splice(index, 1);
  return "OK DESPAWN id=" + args[0] + " active=" + store.aliveCount(state);
}

module.exports = {
  MAX_ENEMY_HP, MAX_THREAT, intArg, cmdInit, cmdSpawn, cmdEngage, cmdCover,
  cmdStep, cmdDespawn,
};
