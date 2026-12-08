"use strict";
// Domain atoms and exact integer combat formulas.

const READY = "READY";
const ASSIGNED = "ASSIGNED";
const OPEN = "OPEN";
const CLEARED = "CLEARED";
const FAILED = "FAILED";
const LIGHT = "light";
const HEAVY = "heavy";

function sniperCost(skill, stealth, weapon) {
  const gear = weapon === HEAVY ? 20 : 0;
  return 30 + 2 * skill + stealth + gear;
}

function shotPower(skill, stealth, weapon) {
  const gear = weapon === HEAVY ? 18 : 10;
  return 2 * skill + stealth + gear;
}

function missionTarget(threat, difficulty) {
  return threat + 8 * difficulty;
}

function buildSniper(id, skill, stealth, weapon) {
  if (weapon !== LIGHT && weapon !== HEAVY) throw new Error("range");
  if (skill < 0 || skill > 100 || stealth < 0 || stealth > 100) {
    throw new Error("range");
  }
  return { id, skill, stealth, weapon, status: READY, cleared: 0 };
}

function buildMission(id, threat, difficulty, reward) {
  if (threat < 10 || threat > 240 || difficulty < 1 || difficulty > 5) {
    throw new Error("range");
  }
  if (reward < 0 || reward > 1000) throw new Error("range");
  return { id, threat, difficulty, reward, status: OPEN, sniper: null };
}

function powerOf(sniper) {
  return shotPower(sniper.skill, sniper.stealth, sniper.weapon);
}

function targetOf(mission) {
  return missionTarget(mission.threat, mission.difficulty);
}

module.exports = {
  READY, ASSIGNED, OPEN, CLEARED, FAILED, LIGHT, HEAVY,
  sniperCost, shotPower, missionTarget, buildSniper, buildMission,
  powerOf, targetOf,
};
