"use strict";

const { aliveUnits, teamAlive } = require("./query");

function meanHp(units) {
  if (units.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < units.length; i += 1) {
    total += units[i].hp;
  }
  return Math.floor(total / units.length);
}

function medianHp(units) {
  if (units.length === 0) {
    return 0;
  }
  const values = units.map((unit) => unit.hp).sort((a, b) => a - b);
  return values[Math.floor((values.length - 1) / 2)];
}

function topKiller(arena) {
  let best = null;
  for (let i = 0; i < arena.order.length; i += 1) {
    const unit = arena.order[i];
    if (best === null) {
      best = unit;
    } else if (unit.kills > best.kills) {
      best = unit;
    } else if (unit.kills === best.kills && unit.uid < best.uid) {
      best = unit;
    }
  }
  if (best === null) {
    return { id: "-", kills: 0 };
  }
  return { id: best.uid, kills: best.kills };
}

function teamLine(arena, team) {
  const units = teamAlive(arena, team);
  let hpTotal = 0;
  let atkTotal = 0;
  for (let i = 0; i < units.length; i += 1) {
    hpTotal += units[i].hp;
    atkTotal += units[i].atk;
  }
  return "TEAM " + team + " " + String(units.length) + " " + String(hpTotal) + " "
    + String(atkTotal);
}

function cmdStats(arena, tokens) {
  if (!arena.initialized) {
    return ["ERR NO_STATE"];
  }
  if (tokens.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const living = aliveUnits(arena);
  const eliminated = arena.order.length - living.length;
  const killer = topKiller(arena);
  const header = "OK STATS " + String(living.length) + " " + String(eliminated) + " "
    + String(arena.damageTotal) + " " + String(meanHp(living)) + " "
    + String(medianHp(living)) + " " + killer.id + " " + String(killer.kills);
  return [header, teamLine(arena, "A"), teamLine(arena, "B")];
}

module.exports = { meanHp, medianHp, topKiller, teamLine, cmdStats };
