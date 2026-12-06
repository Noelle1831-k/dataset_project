"use strict";

const P = require("./parser");

function equipBit(equipName) {
  const idx = P.parseChoice(equipName, P.EQUIPS);
  if (idx === null) {
    return 0;
  }
  return 1 << idx;
}

function compatible(member, exercise) {
  if (exercise.equip === "none") {
    return true;
  }
  return (member.equip & equipBit(exercise.equip)) !== 0;
}

function fitsBudget(exercise, remaining) {
  if (remaining < 0) {
    return false;
  }
  return exercise.minutes <= remaining;
}

function collectEligible(store, member, remaining) {
  const pool = [];
  const keys = Object.keys(store.exercises);
  for (let i = 0; i < keys.length; i += 1) {
    const exercise = store.exercises[keys[i]];
    if (!compatible(member, exercise)) {
      continue;
    }
    if (remaining !== null && !fitsBudget(exercise, remaining)) {
      continue;
    }
    pool.push(exercise);
  }
  return pool;
}

function scanByMuscle(store, muscleName) {
  const ids = Object.keys(store.exercises).sort();
  const out = [];
  for (let i = 0; i < ids.length; i += 1) {
    const exercise = store.exercises[ids[i]];
    if (exercise.muscle === muscleName) {
      out.push(exercise);
    }
  }
  return out;
}

function muscleOf(store, exId) {
  const exercise = store.exercises[exId];
  if (exercise === undefined) {
    return "";
  }
  return exercise.muscle;
}

function distinctExercises(sessions) {
  const seen = Object.create(null);
  let total = 0;
  for (let i = 0; i < sessions.length; i += 1) {
    const key = sessions[i].exercise;
    if (seen[key] === undefined) {
      seen[key] = 1;
      total += 1;
    }
  }
  return total;
}

module.exports = {
  equipBit,
  compatible,
  fitsBudget,
  collectEligible,
  scanByMuscle,
  muscleOf,
  distinctExercises,
};
