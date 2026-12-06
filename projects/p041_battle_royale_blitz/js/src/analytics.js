"use strict";

const query = require("./query");

function hpTotal(players) {
  let total = 0;
  for (const p of players) {
    total += p.hp;
  }
  return total;
}

function hpMean(players) {
  const n = players.length;
  if (n === 0) {
    return 0;
  }
  return Math.floor(hpTotal(players) / n);
}

function killsTotal(players) {
  let total = 0;
  for (const p of players) {
    total += p.kills;
  }
  return total;
}

function zoneOccupancy(a, players) {
  let inside = 0;
  for (const p of players) {
    if (p.x < a.zw && p.y < a.zh) {
      inside += 1;
    }
  }
  return inside;
}

function statsReport(a) {
  const players = query.alive(a);
  const aliveCount = players.length;
  const total = hpTotal(players);
  const mean = hpMean(players);
  const kills = killsTotal(players);
  const squads = query.distinctSquads(players);
  const best = query.maxWeapon(players);
  const inside = zoneOccupancy(a, players);
  const lines = [];
  lines.push("STATS alive " + String(aliveCount));
  lines.push("STATS hp_total " + String(total));
  lines.push("STATS hp_mean " + String(mean));
  lines.push("STATS kills_total " + String(kills));
  lines.push("STATS squads " + String(squads));
  lines.push("STATS best_weapon " + String(best));
  lines.push("STATS in_zone " + String(inside));
  lines.push("OK STATS " + String(aliveCount));
  return lines;
}

module.exports = { hpTotal, hpMean, killsTotal, zoneOccupancy, statsReport };
