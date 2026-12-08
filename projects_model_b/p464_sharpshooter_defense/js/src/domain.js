"use strict";

const RIFLE_STATS = {
  M24: { damage: 18, magazine: 12, range: 55 },
  AWM: { damage: 30, magazine: 8, range: 75 },
  BARRETT: { damage: 42, magazine: 5, range: 92 }
};

function createSniper(ident, lane, rifle, skill) {
  const profile = RIFLE_STATS[rifle];
  const damage = profile.damage + Math.floor((profile.damage * skill) / 100);
  return {
    ident: ident,
    lane: lane,
    rifle: rifle,
    skill: skill,
    ammo: profile.magazine,
    damage: damage,
    rangeLimit: profile.range,
    score: 0,
    kills: 0,
    shots: 0
  };
}

function createEnemy(ident, lane, hp, speed, reward) {
  return {
    ident: ident,
    lane: lane,
    hp: hp,
    maxHp: hp,
    speed: speed,
    reward: reward,
    progress: 0,
    active: true
  };
}

function breachDamage(enemy) {
  return 5 + Math.floor(enemy.hp / 10);
}

function applyHit(enemy, damage) {
  const remaining = enemy.hp - damage;
  if (remaining <= 0) {
    enemy.hp = 0;
    enemy.active = false;
    return { remaining: 0, killed: true };
  }
  enemy.hp = remaining;
  return { remaining: remaining, killed: false };
}

module.exports = { RIFLE_STATS, createSniper, createEnemy, breachDamage, applyHit };
