"use strict";

const query = require("./query");

function meanHp(state) {
  const summary = query.aliveSummary(state);
  if (summary.count === 0) {
    return 0;
  }
  return Math.floor(summary.hp / summary.count);
}

function healthPercent(state) {
  let hpSum = 0;
  let maxSum = 0;
  for (let i = 0; i < state.enemies.length; i += 1) {
    const record = state.enemies[i];
    if (record.alive) {
      hpSum += record.hp;
      maxSum += record.maxhp;
    }
  }
  if (maxSum === 0) {
    return 0;
  }
  return Math.floor((hpSum * 100) / maxSum);
}

function statsLine(state) {
  if (!state.init) {
    return "ERR NOINIT";
  }
  const total = state.enemies.length;
  const alive = query.aliveSummary(state);
  const dead = query.deadSummary(state);
  let out = "STATS n=" + total + " a=" + alive.count + " d=" + dead.count;
  out += " kills=" + state.kills + " hp=" + alive.hp + " reward=" + dead.reward;
  out += " mean=" + meanHp(state) + " pct=" + healthPercent(state);
  out += " best=" + state.best + " score=" + state.score;
  return out;
}

module.exports = { meanHp, healthPercent, statsLine };
