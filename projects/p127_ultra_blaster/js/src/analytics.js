"use strict";

const parser = require("./parser");
const store = require("./store");

function average(values) {
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < values.length; i += 1) {
    total += values[i];
  }
  return Math.floor(total / values.length);
}

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice(0).sort(function (left, right) {
    return left - right;
  });
  const size = ordered.length;
  const mid = Math.floor(size / 2);
  if (size % 2 === 1) {
    return ordered[mid];
  }
  return Math.floor((ordered[mid - 1] + ordered[mid]) / 2);
}

function totalThreat(state) {
  const alive = store.aliveEnemies(state);
  let total = 0;
  for (let i = 0; i < alive.length; i += 1) {
    total += 2 * alive[i].hp + alive[i].value;
  }
  return total;
}

function statLine(state) {
  const alive = store.aliveEnemies(state);
  const hps = [];
  for (let i = 0; i < alive.length; i += 1) {
    hps.push(alive[i].hp);
  }
  const parts = [
    "STATS tick=" + state.tick,
    "score=" + state.score,
    "credits=" + state.credits,
    "kills=" + state.kills,
    "hull=" + state.hull,
    "fuel=" + state.fuel,
    "level=" + state.level,
    "alive=" + alive.length,
    "threat=" + totalThreat(state),
    "avg_hp=" + average(hps),
    "med_hp=" + median(hps),
    "collisions=" + state.collisions,
  ];
  return parts.join(" ");
}

function stateLine(state) {
  const status = state.over ? "DESTROYED" : "ACTIVE";
  const parts = [
    "STATE tick=" + state.tick,
    "pos=" + state.px + "," + state.py,
    "hull=" + state.hull,
    "fuel=" + state.fuel,
    "level=" + state.level,
    "score=" + state.score,
    "credits=" + state.credits,
    "kills=" + state.kills,
    "alive=" + store.countAlive(state),
    "collisions=" + state.collisions,
    "status=" + status,
  ];
  return parts.join(" ");
}

function opStats(state) {
  if (state.width === 0) {
    return parser.fail("NO_INIT");
  }
  return statLine(state);
}

function opState(state) {
  if (state.width === 0) {
    return parser.fail("NO_INIT");
  }
  return stateLine(state);
}

module.exports = { average, median, totalThreat, statLine, stateLine, opStats, opState };
