"use strict";

const store = require("./store");

function summarize(state) {
  const living = store.alive_enemies(state);
  let threatTotal = 0;
  let hpTotal = 0;
  let maxThreat = 0;
  for (const enemy of living) {
    threatTotal += enemy.threat;
    hpTotal += enemy.hp;
    if (enemy.threat > maxThreat) {
      maxThreat = enemy.threat;
    }
  }
  const count = living.length;
  let average = 0;
  if (count > 0) {
    average = Math.floor(hpTotal / count);
  }
  return { alive: count, threat_total: threatTotal, avg_hp: average, max_threat: maxThreat };
}

function stats_line(state) {
  const summary = summarize(state);
  return "STATS level=" + state.level + " alive=" + summary.alive +
    " defeated=" + state.defeated + " threat_total=" + summary.threat_total +
    " avg_hp=" + summary.avg_hp + " max_threat=" + summary.max_threat +
    " score=" + state.score + " energy=" + state.energy +
    " stealth=" + state.stealth + " pos=" + state.position;
}

function state_line(state) {
  const summary = summarize(state);
  return "STATE level=" + state.level + " tick=" + state.tick +
    " pos=" + state.position + "/" + store.rooms_for(state.level) +
    " energy=" + state.energy + "/" + state.max_energy +
    " stealth=" + state.stealth + " score=" + state.score +
    " alive=" + summary.alive + " defeated=" + state.defeated +
    " down=" + state.down + " history=" + state.history.length;
}

module.exports = { summarize, stats_line, state_line };
