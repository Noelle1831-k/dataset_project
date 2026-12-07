"use strict";

const store = require("./store");

function liveHpList(state) {
  const values = [];
  for (const enemy of state.enemies) {
    if (enemy.alive) {
      values.push(enemy.hp);
    }
  }
  return values;
}

function integerMean(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const value of values) {
    total += value;
  }
  return Math.floor(total / values.length);
}

function lowerMedian(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((a, b) => a - b);
  const index = Math.floor((ordered.length - 1) / 2);
  return ordered[index];
}

function topThreat(state) {
  let best = 0;
  for (const enemy of state.enemies) {
    if (enemy.alive && enemy.threat > best) {
      best = enemy.threat;
    }
  }
  return best;
}

function killBasisPoints(state) {
  if (state.shots === 0) {
    return 0;
  }
  return Math.floor((state.kills * 10000) / state.shots);
}

function cmdStats(state, args) {
  if (args.length !== 0) {
    return "ERR ARG_COUNT";
  }
  const values = liveHpList(state);
  return "OK STATS tick=" + state.tick + " hp=" + state.hp + " max_hp=" +
    state.maxHp + " ammo=" + state.ammo + " ammo_cap=" + state.ammoCap +
    " armor=" + state.armor + " cover=" + state.cover + " score=" + state.score +
    " kills=" + state.kills + " shots=" + state.shots + " kill_bp=" +
    killBasisPoints(state) + " alive=" + store.aliveCount(state) + " dead=" +
    store.deadCount(state) + " threat=" + store.totalThreat(state) + " avg_hp=" +
    integerMean(values) + " med_hp=" + lowerMedian(values) + " top_threat=" +
    topThreat(state) + " status=" + state.status;
}

module.exports = {
  liveHpList, integerMean, lowerMedian, topThreat, killBasisPoints, cmdStats,
};
