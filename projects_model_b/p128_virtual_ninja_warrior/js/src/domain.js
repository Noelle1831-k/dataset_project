'use strict';

const STATUS_ACTIVE = 'ACTIVE';
const STATUS_DOWN = 'DOWN';
const TIER_NAMES = Object.freeze(['GENIN', 'CHUNIN', 'JONIN', 'MASTER']);
const TIER_THRESHOLDS = Object.freeze([0, 50, 100, 200]);

function createNinja(ident, name, hp, stamina, stealth) {
  if (hp < 1 || hp > 100 || stamina < 0 || stamina > 100 || stealth < 0 || stealth > 100) {
    throw new RangeError('invalid ninja vital statistics');
  }
  return {
    ident,
    name,
    hp,
    stamina,
    stealth,
    score: 0,
    missions: 0,
    status: STATUS_ACTIVE,
  };
}

function cloneNinja(ninja) {
  return {
    ident: ninja.ident,
    name: ninja.name,
    hp: ninja.hp,
    stamina: ninja.stamina,
    stealth: ninja.stealth,
    score: ninja.score,
    missions: ninja.missions,
    status: ninja.status,
  };
}

function statusForHp(hp) {
  return hp > 0 ? STATUS_ACTIVE : STATUS_DOWN;
}

function tierForScore(score) {
  let label = TIER_NAMES[0];
  for (let index = 0; index < TIER_THRESHOLDS.length; index += 1) {
    if (score >= TIER_THRESHOLDS[index]) {
      label = TIER_NAMES[index];
    }
  }
  return label;
}

function tierRankForScore(score) {
  let rank = 0;
  for (let index = 0; index < TIER_THRESHOLDS.length; index += 1) {
    if (score >= TIER_THRESHOLDS[index]) {
      rank = index;
    }
  }
  return rank;
}

function compareIdentifiers(left, right) {
  const leftSymbols = Array.from(left);
  const rightSymbols = Array.from(right);
  const sharedLength = Math.min(leftSymbols.length, rightSymbols.length);
  for (let index = 0; index < sharedLength; index += 1) {
    const leftCode = leftSymbols[index].codePointAt(0);
    const rightCode = rightSymbols[index].codePointAt(0);
    if (leftCode !== rightCode) {
      return leftCode < rightCode ? -1 : 1;
    }
  }
  if (leftSymbols.length === rightSymbols.length) {
    return 0;
  }
  return leftSymbols.length < rightSymbols.length ? -1 : 1;
}

module.exports = {
  STATUS_ACTIVE,
  STATUS_DOWN,
  TIER_NAMES,
  TIER_THRESHOLDS,
  createNinja,
  cloneNinja,
  statusForHp,
  tierForScore,
  tierRankForScore,
  compareIdentifiers,
};
