"use strict";

const CLASS_BONUS = 25;
const ROLE_BONUS = 100;
const PAIR_BONUS = 60;

function evaluateParty(roster, party) {
  if (party.length === 0) {
    return [0, 0, 0, 0];
  }
  const byId = new Map();
  for (let i = 0; i < roster.length; i += 1) {
    byId.set(roster[i].id, roster[i]);
  }
  const chosen = [];
  for (let i = 0; i < party.length; i += 1) {
    const ch = byId.get(party[i]);
    if (ch !== undefined) {
      chosen.push(ch);
    }
  }
  let base = 0;
  const classes = new Set();
  for (let i = 0; i < chosen.length; i += 1) {
    base += chosen[i].power;
    classes.add(chosen[i].cls);
  }
  let pair = 0;
  let i = 0;
  const count = chosen.length;
  while (i < count) {
    let j = i + 1;
    while (j < count) {
      const left = chosen[i];
      const right = chosen[j];
      const total = left.synergy + right.synergy;
      if (left.cls === right.cls) {
        pair += Math.floor(total / 4);
      } else {
        pair += Math.floor(total / 2);
      }
      j += 1;
    }
    i += 1;
  }
  let bonus = classes.size * CLASS_BONUS;
  if (classes.has("tank")) {
    bonus += ROLE_BONUS;
  }
  if (classes.has("healer")) {
    bonus += ROLE_BONUS;
  }
  if (classes.has("tank") && classes.has("healer")) {
    bonus += PAIR_BONUS;
  }
  return [base + pair + bonus, base, pair, bonus];
}

function rosterStats(roster) {
  const count = roster.length;
  if (count === 0) {
    return [0, 0, 0, 0, 0, 0];
  }
  let total = 0;
  let low = roster[0].power;
  let high = roster[0].power;
  const classes = new Set();
  for (let i = 0; i < roster.length; i += 1) {
    const power = roster[i].power;
    total += power;
    if (power < low) {
      low = power;
    }
    if (power > high) {
      high = power;
    }
    classes.add(roster[i].cls);
  }
  return [count, total, Math.floor(total / count), low, high, classes.size];
}

module.exports = { evaluateParty, rosterStats };
