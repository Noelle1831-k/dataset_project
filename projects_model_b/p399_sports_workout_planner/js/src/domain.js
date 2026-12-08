"use strict";

const SPORTS = Object.freeze(["RUN", "SWIM", "CYCLE", "LIFT"]);
const GOALS = Object.freeze(["ENDURANCE", "POWER", "RECOVERY"]);
const TIPS = Object.freeze({
  BASE: "FOUNDATION_CONSISTENCY",
  RECOVERY: "TECHNIQUE_FIRST",
  BUILD: "PROGRESSIVE_OVERLOAD",
  PEAK: "DELOAD_AND_MOBILITY",
});

function createSession(seq, sets, reps, load, rpe) {
  const volume = sets * reps * load;
  return {
    seq,
    sets,
    reps,
    load,
    rpe,
    volume,
    strain: volume * rpe,
  };
}

function createPlan(planId, sport, goal, weeks, weekly) {
  return {
    planId,
    sport,
    goal,
    weeks,
    weekly,
    sessions: [],
  };
}

function capacityOf(plan) {
  return plan.weeks * plan.weekly;
}

function totalStrain(plan) {
  let total = 0;
  for (const session of plan.sessions) {
    total += session.strain;
  }
  return total;
}

function statusFor(plan) {
  const count = plan.sessions.length;
  if (count === 0) {
    return "BASE";
  }
  const average = Math.floor(totalStrain(plan) / count);
  if (average >= 3000) {
    return "PEAK";
  }
  if (average >= 1200) {
    return "BUILD";
  }
  return "RECOVERY";
}

function tipFor(plan) {
  return TIPS[statusFor(plan)] || TIPS.BASE;
}

module.exports = {
  SPORTS,
  GOALS,
  TIPS,
  createSession,
  createPlan,
  capacityOf,
  totalStrain,
  statusFor,
  tipFor,
};
