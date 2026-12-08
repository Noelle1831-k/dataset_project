"use strict";

const MIN_STAT = 1;
const MAX_STAT = 10;
const MAX_WEAPON = 5;
const MAX_HEAT = 99;
const HEAT_ALERT = 40;
const HEAT_LOCKDOWN = 60;
const MAX_DISTRICTS = 12;
const MAX_BUDGET = 9999;
const TRACKS = ["skill", "stealth", "weapon"];
const TRACK_CAP = { skill: 10, stealth: 10, weapon: 5 };
const UPGRADE_COST = { skill: 9, stealth: 7, weapon: 12 };

function createVigilante(vid, skill, stealth) {
  return {
    vid,
    skill,
    stealth,
    weapon: 0,
    score: 0,
    captures: 0,
    deployments: 0,
    heat: 0
  };
}

function createCampaign(districts, budget) {
  return { districts, budget, turn: 0, initialized: true };
}

function effective(vig) {
  return vig.skill * 3 + vig.stealth * 2 + vig.weapon * 5;
}

function statusOf(vig) {
  if (vig.heat >= HEAT_LOCKDOWN) {
    return "LOCKDOWN";
  }
  if (vig.heat >= HEAT_ALERT) {
    return "ALERT";
  }
  return "CLEAR";
}

function alertLabel(vig) {
  return vig.heat >= HEAT_ALERT ? "HIGH" : "LOW";
}

function addHeat(vig, amount) {
  vig.heat = Math.min(MAX_HEAT, vig.heat + amount);
}

function addScore(vig, amount) {
  vig.score = Math.max(0, vig.score + amount);
}

function trackValue(vig, track) {
  if (track === "skill") {
    return vig.skill;
  }
  if (track === "stealth") {
    return vig.stealth;
  }
  return vig.weapon;
}

function setTrack(vig, track, value) {
  if (track === "skill") {
    vig.skill = value;
  } else if (track === "stealth") {
    vig.stealth = value;
  } else {
    vig.weapon = value;
  }
}

module.exports = {
  MIN_STAT,
  MAX_STAT,
  MAX_WEAPON,
  MAX_HEAT,
  HEAT_ALERT,
  HEAT_LOCKDOWN,
  MAX_DISTRICTS,
  MAX_BUDGET,
  TRACKS,
  TRACK_CAP,
  UPGRADE_COST,
  createVigilante,
  createCampaign,
  effective,
  statusOf,
  alertLabel,
  addHeat,
  addScore,
  trackValue,
  setTrack
};
