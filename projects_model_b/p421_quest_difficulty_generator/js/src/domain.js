"use strict";
// Quest values, integer scoring, and grade invariants.

const GRADES = ["EASY", "NORMAL", "HARD", "EPIC"];
const LIMITS = { power: [0, 999], skill: [0, 999], time: [1, 240], tier: [1, 5] };

function inRange(value, key) {
  const bounds = LIMITS[key];
  return value >= bounds[0] && value <= bounds[1];
}

function computeScore(power, skill, timeLimit, tier) {
  const base = Math.floor((power * 40 + skill * 30) / 100);
  const urgency = Math.floor(((240 - timeLimit) * 15) / 100);
  const tierBonus = (tier - 1) * 40;
  return base + urgency + tierBonus;
}

function gradeFor(score) {
  if (score <= 150) return "EASY";
  if (score <= 350) return "NORMAL";
  if (score <= 600) return "HARD";
  return "EPIC";
}

function buildQuest(qid, power = 0, skill = 0, timeLimit = 240, tier = 1) {
  const attributes = { power, skill, time: timeLimit, tier };
  for (const key of Object.keys(attributes)) {
    if (!inRange(attributes[key], key)) {
      const error = new Error("BAD_ARG");
      error.code = "BAD_ARG";
      throw error;
    }
  }
  const score = computeScore(power, skill, timeLimit, tier);
  return { qid, power, skill, time: timeLimit, tier, score, grade: gradeFor(score) };
}

function reviseQuest(quest, power, skill, timeLimit, tier) {
  return buildQuest(
    quest.qid,
    power === undefined ? quest.power : power,
    skill === undefined ? quest.skill : skill,
    timeLimit === undefined ? quest.time : timeLimit,
    tier === undefined ? quest.tier : tier,
  );
}

function cloneQuest(quest) {
  return { ...quest };
}

module.exports = { GRADES, buildQuest, computeScore, gradeFor, reviseQuest, cloneQuest };
