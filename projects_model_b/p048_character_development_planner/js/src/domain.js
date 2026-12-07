"use strict";

const ROLE_TABLE = {
  warrior: [70, 30],
  mage: [30, 70],
  rogue: [40, 60],
  cleric: [35, 65],
  ranger: [55, 45],
};

const PATH_TABLE = {
  bulwark: [70, 30],
  arcana: [25, 75],
  hybrid: [50, 50],
};

const ROLES = ["warrior", "mage", "rogue", "cleric", "ranger"];
const PATHS = ["bulwark", "arcana", "hybrid"];
const TIERS = [
  [150, "legend"],
  [100, "elite"],
  [60, "veteran"],
  [30, "journeyman"],
];

const LIMITS = {
  levelLow: 1,
  levelHigh: 60,
  xpLow: 0,
  xpHigh: 100000,
  attrLow: 0,
  attrHigh: 300,
  skillLow: 0,
  skillHigh: 300,
  poolBase: 8,
  poolPerLevel: 2,
};

function basePool(level) {
  return LIMITS.poolBase + level * LIMITS.poolPerLevel;
}

function weightedScore(role, attr, skill) {
  const weights = ROLE_TABLE[role];
  return Math.floor((attr * weights[0] + skill * weights[1]) / 100);
}

function powerOf(role, attr, skill, level, xp) {
  return weightedScore(role, attr, skill) + level * 5 + Math.floor(xp / 100);
}

function tierOf(power) {
  for (const [floor, label] of TIERS) {
    if (power >= floor) {
      return label;
    }
  }
  return "novice";
}

function createCharacter(cid, name, role, lvl, xp, attr, skill) {
  const hero = {
    cid,
    name,
    role,
    lvl,
    xp,
    attr,
    skill,
    pool: basePool(lvl),
    power() {
      return powerOf(this.role, this.attr, this.skill, this.lvl, this.xp);
    },
    tier() {
      return tierOf(this.power());
    },
    snapshot() {
      return [this.attr, this.skill, this.pool];
    },
    restore(snap) {
      this.attr = snap[0];
      this.skill = snap[1];
      this.pool = snap[2];
    },
  };
  return hero;
}

module.exports = {
  ROLE_TABLE,
  PATH_TABLE,
  ROLES,
  PATHS,
  LIMITS,
  basePool,
  weightedScore,
  powerOf,
  tierOf,
  createCharacter,
};
