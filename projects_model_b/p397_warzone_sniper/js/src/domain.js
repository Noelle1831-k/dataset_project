"use strict";

const ACTIVE = 0;
const ELIMINATED = 1;
const MISSION_ACTIVE = 0;
const MISSION_FAILED = 1;
const MISSION_COMPLETED = 2;

const TARGET_LABELS = ["ACTIVE", "ELIMINATED"];
const MISSION_LABELS = ["ACTIVE", "FAILED", "COMPLETED"];

function validId(text) {
  if (!text || text.length > 15) {
    return false;
  }
  const first = text.charCodeAt(0);
  const letter = (first >= 65 && first <= 90) || (first >= 97 && first <= 122);
  if (!letter) {
    return false;
  }
  for (let index = 1; index < text.length; index += 1) {
    const code = text.charCodeAt(index);
    const alpha = (code >= 65 && code <= 90) || (code >= 97 && code <= 122);
    const digit = code >= 48 && code <= 57;
    if (!alpha && !digit && code !== 95 && code !== 45) {
      return false;
    }
  }
  return true;
}

function maxHp(armor) {
  return 80 + armor * 15;
}

function buildTarget(ident, distance, threat, priority, armor) {
  if (!validId(ident)) {
    throw new Error("BAD_ARG");
  }
  if (distance < 100 || distance > 2500) {
    throw new Error("BAD_VALUE");
  }
  if (threat < 0 || threat > 100) {
    throw new Error("BAD_VALUE");
  }
  if (priority < 1 || priority > 5) {
    throw new Error("BAD_VALUE");
  }
  if (armor < 0 || armor > 20) {
    throw new Error("BAD_VALUE");
  }
  return {
    ident,
    distance,
    threat,
    priority,
    armor,
    hp: maxHp(armor),
    status: ACTIVE,
    shots: 0,
    best: 0,
  };
}

function identChecksum(ident) {
  let total = 0;
  for (let index = 0; index < ident.length; index += 1) {
    total += (index + 1) * ident.charCodeAt(index);
  }
  return total;
}

function targetLabel(target) {
  return TARGET_LABELS[target.status];
}

function missionLabel(status) {
  return MISSION_LABELS[status];
}

function createMission(overrides = {}) {
  return Object.assign({
    initialized: false,
    difficulty: 2,
    wind: 0,
    visibility: 80,
    ammo: 30,
    seed: 0,
    shots: 0,
    hits: 0,
    misses: 0,
    kills: 0,
    score: 0,
    exposure: 0,
    status: MISSION_ACTIVE,
  }, overrides);
}

module.exports = {
  ACTIVE,
  ELIMINATED,
  MISSION_ACTIVE,
  MISSION_FAILED,
  MISSION_COMPLETED,
  validId,
  maxHp,
  buildTarget,
  identChecksum,
  targetLabel,
  missionLabel,
  createMission,
};
