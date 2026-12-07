'use strict';

const TIER_NAMES = ['EASY', 'MODERATE', 'HARD', 'SEVERE', 'LEGENDARY'];
const READY = 'READY';
const PREPARE = 'PREPARE';
const DEFER = 'DEFER';

function createQuest(qid, base, enemy, skills, minutes, risk) {
  function score() {
    const urgency = Math.max(0, 720 - minutes) * 2;
    return base * 10 + enemy * 3 + skills * 90 + risk * 2 + urgency;
  }

  function tier() {
    const value = score();
    if (value < 1500) return TIER_NAMES[0];
    if (value < 3000) return TIER_NAMES[1];
    if (value < 4500) return TIER_NAMES[2];
    if (value < 6000) return TIER_NAMES[3];
    return TIER_NAMES[4];
  }

  function advice() {
    const value = score();
    if (value < 3000) return READY;
    if (value < 5000) return PREPARE;
    return DEFER;
  }

  function withDynamic(nextEnemy, nextSkills, nextMinutes) {
    return createQuest(qid, base, nextEnemy, nextSkills, nextMinutes, risk);
  }

  return { qid, base, enemy, skills, minutes, risk, score, tier, advice, withDynamic };
}

function validateFields(base, enemy, skills, minutes, risk) {
  return base >= 1 && base <= 100 &&
    enemy >= 0 && enemy <= 1000 &&
    skills >= 0 && skills <= 10 &&
    minutes >= 1 && minutes <= 1440 &&
    risk >= 0 && risk <= 100;
}

function buildQuest(qid, base, enemy, skills, minutes, risk) {
  if (!validateFields(base, enemy, skills, minutes, risk)) {
    return { ok: false, quest: null };
  }
  return { ok: true, quest: createQuest(qid, base, enemy, skills, minutes, risk) };
}

module.exports = { TIER_NAMES, READY, PREPARE, DEFER, createQuest, buildQuest };
