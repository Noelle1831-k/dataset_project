"use strict";

const store = require("./store");

function engage(state, enemyId, weapon) {
  if (state.down === 1) {
    return "ERR DOWN";
  }
  const base = store.WEAPONS[weapon];
  if (base === undefined) {
    return "ERR WEAPON";
  }
  const enemy = store.find_enemy(state, enemyId);
  if (enemy === null || enemy.alive === 0) {
    return "ERR NO_TARGET";
  }
  const bonus = Math.floor((state.stealth + state.level) / 8);
  let net = base + bonus - enemy.armor;
  if (net < 1) {
    net = 1;
  }
  if (net >= enemy.hp) {
    enemy.hp = 0;
    enemy.alive = 0;
    state.defeated += 1;
    state.score += enemy.threat + 5 * state.level;
    state.energy -= 2;
    if (state.energy < 0) {
      state.energy = 0;
    }
    state.stealth += 2;
    if (state.stealth > 100) {
      state.stealth = 100;
    }
    state.tick += 1;
    if (state.energy === 0) {
      state.down = 1;
    }
    return "OK ENGAGE KILL " + enemy.id + " dmg=" + net + " score=" + state.score;
  }
  enemy.hp -= net;
  state.energy -= (enemy.armor + 1) * 2;
  if (state.energy < 0) {
    state.energy = 0;
  }
  state.stealth -= 3;
  if (state.stealth < 0) {
    state.stealth = 0;
  }
  state.tick += 1;
  if (state.energy === 0) {
    state.down = 1;
  }
  return "OK ENGAGE HIT " + enemy.id + " dmg=" + net + " hp=" + enemy.hp;
}

function move(state, steps) {
  if (state.down === 1) {
    return "ERR DOWN";
  }
  if (steps < 1 || steps > 99) {
    return "ERR RANGE";
  }
  const target = state.position + steps;
  if (target > store.rooms_for(state.level)) {
    return "ERR BOUNDS";
  }
  const cost = steps * 2 + Math.floor((steps * state.level) / 5);
  if (state.energy < cost) {
    return "ERR ENERGY";
  }
  state.position = target;
  state.energy -= cost;
  state.stealth -= steps;
  if (state.stealth < 0) {
    state.stealth = 0;
  }
  state.score += steps * 2;
  let trap = 0;
  if (target % 7 === 0) {
    trap = state.level * 3;
    state.energy -= trap;
    if (state.energy < 0) {
      state.energy = 0;
    }
  }
  state.tick += 1;
  if (state.energy === 0) {
    state.down = 1;
  }
  return "OK MOVE pos=" + state.position + " energy=" + state.energy + " stealth=" + state.stealth + " trap=" + trap;
}

module.exports = { engage, move };
