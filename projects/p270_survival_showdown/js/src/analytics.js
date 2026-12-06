"use strict";

const { guardInit } = require("./mutations");
const { requireArity } = require("./parser");
const { topBounty, topIds } = require("./ranking");

function totalHp(items) {
  let total = 0;
  for (const enemy of items) {
    total += enemy.hp;
  }
  return total;
}

function meanHp(items) {
  if (items.length === 0) {
    return 0;
  }
  return Math.floor(totalHp(items) / items.length);
}

function medianHp(items) {
  if (items.length === 0) {
    return 0;
  }
  const values = items.map((enemy) => enemy.hp).sort((left, right) => left - right);
  return values[Math.floor((values.length - 1) / 2)];
}

function cmdStats(state, args) {
  guardInit(state);
  requireArity(args, 0);
  const items = state.enemies;
  let totalBounty = 0;
  for (const enemy of items) {
    totalBounty += enemy.bounty;
  }
  const alive = state.alive ? 1 : 0;
  const line =
    "STATS tick=" + state.tick + " arena=" + state.arena + " enemies=" + items.length +
    " alive=" + alive + " hp=" + state.hp + " ammo=" + state.ammo +
    " score=" + state.score + " kills=" + state.kills + " best_combo=" + state.bestCombo +
    " total_hp=" + totalHp(items) + " total_bounty=" + totalBounty +
    " mean_hp=" + meanHp(items) + " median_hp=" + medianHp(items) +
    " top_bounty=" + topBounty(items) + " top=" + topIds(items, 3);
  return [line];
}

module.exports = { totalHp, meanHp, medianHp, cmdStats };
