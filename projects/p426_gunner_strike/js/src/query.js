"use strict";

const store = require("./store");

function stateLine(state) {
  if (!state.init) {
    return "ERR NOINIT";
  }
  let out = "STATE tick=" + state.tick + " hp=" + state.hp + "/" + state.maxhp;
  out += " ammo=" + state.ammo + " score=" + state.score + " x=" + state.x;
  out += " kills=" + state.kills + " combo=" + state.combo + " best=" + state.best;
  out += " power=" + state.power + " armor=" + state.armor;
  out += " ammo_up=" + state.ammo_up;
  return out;
}

function select(state, mode) {
  const enemies = state.enemies;
  const kept = [];
  for (let i = 0; i < enemies.length; i += 1) {
    const record = enemies[i];
    if (mode === "all") {
      kept.push(record);
    } else if (mode === "alive" && record.alive) {
      kept.push(record);
    } else if (mode === "dead" && !record.alive) {
      kept.push(record);
    }
  }
  return kept;
}

function aliveSummary(state) {
  const alive = select(state, "alive");
  let totalHp = 0;
  for (let i = 0; i < alive.length; i += 1) {
    totalHp += alive[i].hp;
  }
  return { count: alive.length, hp: totalHp };
}

function deadSummary(state) {
  const dead = select(state, "dead");
  let totalReward = 0;
  for (let i = 0; i < dead.length; i += 1) {
    totalReward += dead[i].reward;
  }
  return { count: dead.length, reward: totalReward };
}

function rosterCount(state) {
  return store.rosterSize(state);
}

module.exports = { stateLine, select, aliveSummary, deadSummary, rosterCount };
