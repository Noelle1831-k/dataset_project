"use strict";

const ranking = require("./ranking");

function livingHp(arena) {
  const hp = [];
  for (const f of arena.living()) {
    hp.push(f.hp);
  }
  hp.sort((a, b) => a - b);
  return hp;
}

function averageHp(arena) {
  const values = livingHp(arena);
  if (values.length === 0) {
    return 0;
  }
  let total = 0;
  for (const v of values) {
    total += v;
  }
  return Math.floor(total / values.length);
}

function medianHp(arena) {
  const values = livingHp(arena);
  if (values.length === 0) {
    return 0;
  }
  return values[Math.floor((values.length - 1) / 2)];
}

function doStats(arena) {
  const avg = averageHp(arena);
  const med = medianHp(arena);
  const leader = ranking.weaponLeader(arena);
  const text = "OK STATS " + arena.tick + " " + arena.moves + " " + arena.attacks + " "
    + arena.pickups + " " + arena.damage + " " + arena.kills + " " + avg + " " + med + " " + leader;
  return [text];
}

module.exports = { livingHp, averageHp, medianHp, doStats };
