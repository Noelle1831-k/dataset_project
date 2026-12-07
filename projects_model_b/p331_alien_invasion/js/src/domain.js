"use strict";
// Entity constants and deterministic combat arithmetic.

const TYPES = {
  drone: [3, 10, 2, 5],
  brute: [5, 18, 3, 10],
  boss: [8, 30, 5, 20],
};
const WEAPONS = { rifle: [30, 5], plasma: [55, 8], emp: [45, 6] };
const BANDS = [[500, "LOW"], [1500, "GUARDED"], [4000, "ELEVATED"]];

function normalizeSector(raw) {
  if (raw.length !== 1) return null;
  const upper = raw.toUpperCase();
  return upper >= "A" && upper <= "Z" ? upper : null;
}

function buildAlien(ident, sector, kind, power, difficulty) {
  const [hpFactor, diffFactor, scoreFactor, bonus] = TYPES[kind];
  const maxHp = power * hpFactor + difficulty * diffFactor;
  return { ident, sector, kind, power, hp: maxHp, maxHp,
    status: "active", reward: power * scoreFactor + bonus };
}

function resolveDamage(kind, weapon, difficulty) {
  const [base, perLevel] = WEAPONS[weapon];
  let raw = base + perLevel * difficulty;
  if (kind === "boss") raw -= 15;
  return Math.max(5, raw);
}

function threatBand(totalPower) {
  for (const [limit, label] of BANDS) {
    if (totalPower <= limit) return label;
  }
  return "CRITICAL";
}

module.exports = { TYPES, WEAPONS, normalizeSector, buildAlien, resolveDamage, threatBand };
