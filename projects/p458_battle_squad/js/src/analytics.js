"use strict";

const { deployedUnits } = require("./query");
const { unitScore } = require("./ranking");

function rosterTotals(state) {
  let powerSum = 0;
  let armorSum = 0;
  let hpSum = 0;
  for (let i = 0; i < state.units.length; i += 1) {
    const unit = state.units[i];
    powerSum += unit.power;
    armorSum += unit.armor;
    hpSum += unit.hp;
  }
  return [powerSum, armorSum, hpSum];
}

function averageScore(state) {
  if (state.units.length === 0) {
    return 0;
  }
  let total = 0;
  for (let i = 0; i < state.units.length; i += 1) {
    total += unitScore(state.units[i]);
  }
  return Math.floor(total / state.units.length);
}

function medianScore(state) {
  if (state.units.length === 0) {
    return 0;
  }
  const scores = [];
  for (let i = 0; i < state.units.length; i += 1) {
    scores.push(unitScore(state.units[i]));
  }
  scores.sort((a, b) => a - b);
  const middle = Math.floor(scores.length / 2);
  if (scores.length % 2 === 1) {
    return scores[middle];
  }
  return Math.floor((scores[middle - 1] + scores[middle]) / 2);
}

function statsLine(state) {
  const totals = rosterTotals(state);
  const count = state.units.length;
  const active = deployedUnits(state).length;
  const avg = averageScore(state);
  const med = medianScore(state);
  return `STATS ${count} ${active} ${totals[0]} ${totals[1]} ${totals[2]} ${avg} ${med}`;
}

function battle(state, enemyPower, enemyArmor, enemyHp) {
  const units = deployedUnits(state);
  if (units.length === 0) {
    return null;
  }
  let attack = 0;
  let defense = 5 * units.length;
  let health = 0;
  let support = 0;
  for (let i = 0; i < units.length; i += 1) {
    const unit = units[i];
    attack += unit.power;
    defense += unit.armor;
    health += unit.hp;
    if (unit.role === "DPS") {
      attack += Math.floor(unit.power / 2);
    } else if (unit.role === "TANK") {
      defense += Math.floor(unit.armor / 2);
      health += Math.floor(unit.hp / 4);
    } else if (unit.role === "SUPPORT") {
      attack += 10;
      support += 1;
    }
  }
  const maxHealth = health;
  let rounds = 1;
  while (enemyHp > 0 && health > 0) {
    let damage = attack - enemyArmor;
    if (damage < 1) {
      damage = 1;
    }
    enemyHp -= damage;
    if (enemyHp <= 0) {
      return [true, rounds, health];
    }
    let incoming = enemyPower - defense;
    if (incoming < 1) {
      incoming = 1;
    }
    health -= incoming;
    if (health <= 0) {
      return [false, rounds, enemyHp];
    }
    health += support * 8;
    if (health > maxHealth) {
      health = maxHealth;
    }
    rounds += 1;
  }
  return [false, rounds, enemyHp];
}

module.exports = {
  rosterTotals,
  averageScore,
  medianScore,
  statsLine,
  battle,
};
