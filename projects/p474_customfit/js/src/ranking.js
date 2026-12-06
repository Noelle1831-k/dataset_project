"use strict";

const storelib = require("./store");

const GOAL_PREF = {
  strength: { strength: 3, cardio: 1, mobility: 1 },
  cardio: { strength: 1, cardio: 3, mobility: 1 },
  mobility: { strength: 1, cardio: 1, mobility: 3 },
  loss: { strength: 2, cardio: 3, mobility: 1 },
};

const MAX_PLAN_ITEMS = 5;

function goalWeight(goal, category) {
  const table = GOAL_PREF[goal];
  if (table === undefined) {
    return 1;
  }
  const weight = table[category];
  return weight === undefined ? 1 : weight;
}

function exerciseScore(profile, exercise) {
  const weight = goalWeight(profile.goal, exercise.category);
  const gap = Math.abs(exercise.intensity - profile.level);
  const closeness = 10 - gap;
  const durationBonus = Math.max(0, 40 - exercise.duration);
  return weight * 100 + closeness * 6 + durationBonus;
}

function orderCandidates(profile, exercises) {
  const decorated = [];
  for (const exercise of exercises) {
    decorated.push({ score: exerciseScore(profile, exercise), exercise });
  }
  decorated.sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.exercise.eid === right.exercise.eid) {
      return 0;
    }
    return left.exercise.eid < right.exercise.eid ? -1 : 1;
  });
  return decorated.map((entry) => entry.exercise);
}

function planForProfile(store, uid, profile) {
  const ordered = orderCandidates(profile, storelib.allExercises(store));
  const selected = [];
  let total = 0;
  for (const exercise of ordered) {
    if (selected.length >= MAX_PLAN_ITEMS) {
      break;
    }
    if (total + exercise.duration > profile.minutes) {
      continue;
    }
    selected.push({ eid: exercise.eid, duration: exercise.duration });
    total += exercise.duration;
  }
  const restDays = 7 - Math.min(7, Math.floor((total + 29) / 30));
  return { uid, items: selected, total, restDays };
}

module.exports = { GOAL_PREF, goalWeight, exerciseScore, orderCandidates, planForProfile };
