"use strict";
// Domain entities and integer combat invariants.
const ACTIVE = "active";
const KO = "ko";
const GUARD_NONE = "none";
const GUARD_HOLD = "hold";
const GUARD_DODGE = "dodge";
const MAX_METER = 100;
const KO_BONUS = 50;
const STANCES = [GUARD_NONE, GUARD_HOLD, GUARD_DODGE];

function createFighter(id, hp, maxHp, attack) {
  return {
    id,
    hp,
    maxHp,
    attack,
    status: ACTIVE,
    guard: GUARD_NONE,
    meter: 0,
    score: 0,
    kos: 0,
  };
}

function cloneFighter(fighter) {
  return { ...fighter };
}

function fighterLine(fighter) {
  return `FIGHTER id=${fighter.id} hp=${fighter.hp} maxhp=${fighter.maxHp} ` +
    `atk=${fighter.attack} status=${fighter.status} guard=${fighter.guard} ` +
    `meter=${fighter.meter} score=${fighter.score} kos=${fighter.kos}`;
}

function normalizeGuard(mode) {
  if (!STANCES.includes(mode)) throw new Error("guard_mode");
  return mode;
}

function active(fighter) {
  return fighter.status === ACTIVE;
}

function applyStance(target) {
  let divisor = 1;
  if (target.guard === GUARD_HOLD) divisor = 2;
  else if (target.guard === GUARD_DODGE) divisor = 4;
  target.guard = GUARD_NONE;
  return divisor;
}

function applyDamage(attacker, target, damage) {
  target.hp -= damage;
  if (target.hp < 0) target.hp = 0;
  attacker.score += damage;
  if (target.hp === 0) {
    target.status = KO;
    target.guard = GUARD_NONE;
    attacker.kos += 1;
    attacker.score += KO_BONUS;
  }
}

module.exports = {
  ACTIVE, KO, GUARD_NONE, GUARD_HOLD, GUARD_DODGE, MAX_METER, KO_BONUS,
  createFighter, cloneFighter, fighterLine, normalizeGuard, active,
  applyStance, applyDamage,
};
