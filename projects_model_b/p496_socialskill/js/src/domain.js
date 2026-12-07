"use strict";

const SKILLS = Object.freeze(["communication", "empathy", "listening", "teamwork"]);
const DEFAULT_GOAL = 100;
const MAX_TOTAL = 1000;
const BASIS = 10000;

function createUser(uid, name, focus) {
  if (!SKILLS.includes(focus)) return null;
  const points = {};
  const goals = {};
  for (const skill of SKILLS) {
    points[skill] = 0;
    goals[skill] = DEFAULT_GOAL;
  }
  return { uid, name, focus, points, goals };
}

function cloneUser(user) {
  return { ...user, points: { ...user.points }, goals: { ...user.goals } };
}

function skillPct(points, goal) {
  return Math.min(BASIS, Math.floor((points * BASIS) / goal));
}

function totalPoints(user) {
  let total = 0;
  for (const skill of SKILLS) total += user.points[skill];
  return total;
}

function totalGoal(user) {
  let total = 0;
  for (const skill of SKILLS) total += user.goals[skill];
  return total;
}

function levelFor(total) {
  if (total < 100) return "novice";
  if (total < 250) return "developing";
  if (total < 500) return "capable";
  return "confident";
}

function weakestSkill(user) {
  let best = SKILLS[0];
  let bestPct = skillPct(user.points[best], user.goals[best]);
  for (const skill of SKILLS.slice(1)) {
    const pct = skillPct(user.points[skill], user.goals[skill]);
    if (pct < bestPct) {
      best = skill;
      bestPct = pct;
    }
  }
  return { skill: best, pct: bestPct };
}

module.exports = {
  SKILLS, DEFAULT_GOAL, MAX_TOTAL, BASIS,
  createUser, cloneUser, skillPct, totalPoints, totalGoal, levelFor, weakestSkill,
};
