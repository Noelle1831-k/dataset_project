"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");

function doInit(state, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  const hp = parser.parseIntStrict(args[0]);
  const ammo = parser.parseIntStrict(args[1]);
  if (hp === null || ammo === null) {
    return "ERR ARG";
  }
  if (hp < 1 || hp > 1000) {
    return "ERR RANGE";
  }
  if (ammo < 0 || ammo > 500) {
    return "ERR RANGE";
  }
  store.resetState(state, hp, ammo);
  return "INIT " + hp + " " + ammo;
}

function doSpawn(state, args) {
  if (args.length !== 4) {
    return "ERR ARG";
  }
  if (!state.init) {
    return "ERR NOINIT";
  }
  const eid = parser.parseId(args[0]);
  if (eid === null) {
    return "ERR ID";
  }
  if (store.findEnemy(state, eid) >= 0) {
    return "ERR DUP";
  }
  const hp = parser.parseIntStrict(args[1]);
  const armor = parser.parseIntStrict(args[2]);
  const reward = parser.parseIntStrict(args[3]);
  if (hp === null || armor === null || reward === null) {
    return "ERR ARG";
  }
  if (hp < 1 || hp > 9999) {
    return "ERR RANGE";
  }
  if (armor < 0 || armor > 999) {
    return "ERR RANGE";
  }
  if (reward < 0 || reward > 9999) {
    return "ERR RANGE";
  }
  if (store.rosterSize(state) >= store.MAX_ENEMIES) {
    return "ERR CAP";
  }
  history.push(state);
  const index = store.addEnemy(state, eid, hp, armor, reward);
  return "SPAWN " + eid + " " + (index + 1);
}

function doFire(state, args) {
  if (args.length !== 2) {
    return "ERR ARG";
  }
  if (!state.init) {
    return "ERR NOINIT";
  }
  if (state.hp <= 0) {
    return "ERR DEAD";
  }
  const spec = parser.weaponSpec(args[1]);
  if (spec === null) {
    return "ERR WEAPON";
  }
  const index = store.findEnemy(state, args[0]);
  if (index < 0) {
    return "ERR NOENT";
  }
  const target = state.enemies[index];
  if (!target.alive) {
    return "ERR DEADTARGET";
  }
  if (state.ammo < spec.cost) {
    return "ERR AMMO";
  }
  history.push(state);
  state.ammo -= spec.cost;
  state.tick += 1;
  let damage = spec.base + state.power * 9 - target.armor;
  if (damage < 1) {
    damage = 1;
  }
  target.hp -= damage;
  if (target.hp <= 0) {
    target.hp = 0;
    target.alive = false;
    state.kills += 1;
    state.combo += 1;
    if (state.combo > state.best) {
      state.best = state.combo;
    }
    const bonus = target.reward + state.combo * 5;
    state.score += bonus;
    return "HIT " + args[0] + " " + damage + " DOWN " + bonus + " " + state.score;
  }
  state.combo = 0;
  const retaliation = 3 + Math.floor(target.maxhp / 10) + Math.floor(target.armor / 4) - state.armor * 3;
  if (retaliation > 0) {
    state.hp -= retaliation;
    if (state.hp < 0) {
      state.hp = 0;
    }
  }
  return "HIT " + args[0] + " " + damage + " HP " + target.hp + " SELF " + state.hp;
}

function doMove(state, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  if (!state.init) {
    return "ERR NOINIT";
  }
  if (state.hp <= 0) {
    return "ERR DEAD";
  }
  const delta = parser.parseIntStrict(args[0]);
  if (delta === null || delta === 0) {
    return "ERR ARG";
  }
  if (delta > 50 || delta < -50) {
    return "ERR RANGE";
  }
  const nextX = state.x + delta;
  if (nextX < -store.X_LIMIT || nextX > store.X_LIMIT) {
    return "ERR BOUNDS";
  }
  history.push(state);
  state.x = nextX;
  state.tick += 1;
  return "MOVE " + nextX + " " + state.tick;
}

function doUpgrade(state, args) {
  if (args.length !== 1) {
    return "ERR ARG";
  }
  if (!state.init) {
    return "ERR NOINIT";
  }
  const ability = args[0];
  const key = parser.abilityKey(ability);
  if (key === null) {
    return "ERR ABILITY";
  }
  const rank = state[key];
  if (rank >= 3) {
    return "ERR MAX";
  }
  const cost = parser.upgradeCost(ability, rank);
  if (state.score < cost) {
    return "ERR FUNDS";
  }
  history.push(state);
  state.score -= cost;
  state[key] += 1;
  if (ability === "armor") {
    state.maxhp += 20;
    state.hp += 20;
    if (state.hp > state.maxhp) {
      state.hp = state.maxhp;
    }
  } else if (ability === "ammo") {
    state.ammo += 20;
  }
  state.tick += 1;
  return "UPGRADE " + ability + " " + (rank + 1) + " " + cost + " " + state.score;
}

module.exports = { doInit, doSpawn, doFire, doMove, doUpgrade };
