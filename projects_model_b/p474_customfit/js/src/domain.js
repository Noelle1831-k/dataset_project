"use strict";

const GOALS = ["strength", "endurance", "weight_loss", "mobility"];
const EQUIPMENTS = ["bodyweight", "basic", "gym"];
const EQUIP_RANK = { bodyweight: 0, basic: 1, gym: 2 };
const GOAL_POOLS = {
  strength: ["E01", "E02", "E03", "E04", "E07", "E09", "E10", "E15"],
  endurance: ["E08", "E14", "E06", "E05", "E11"],
  weight_loss: ["E05", "E08", "E06", "E14", "E11", "E01", "E04"],
  mobility: ["E12", "E13", "E16", "E03", "E08"],
};

const CATALOG = [
  { code: "E01", name: "Squat", focus: "strength", minLevel: 1, equipment: 0, load: 6 },
  { code: "E02", name: "PushUp", focus: "strength", minLevel: 1, equipment: 0, load: 5 },
  { code: "E03", name: "Plank", focus: "core", minLevel: 1, equipment: 0, load: 4 },
  { code: "E04", name: "Lunge", focus: "strength", minLevel: 2, equipment: 0, load: 7 },
  { code: "E05", name: "Burpee", focus: "cardio", minLevel: 2, equipment: 0, load: 8 },
  { code: "E06", name: "JumpRope", focus: "cardio", minLevel: 2, equipment: 1, load: 7 },
  { code: "E07", name: "Row", focus: "strength", minLevel: 2, equipment: 1, load: 9 },
  { code: "E08", name: "Run", focus: "cardio", minLevel: 1, equipment: 0, load: 8 },
  { code: "E09", name: "Deadlift", focus: "strength", minLevel: 3, equipment: 2, load: 12 },
  { code: "E10", name: "BenchPress", focus: "strength", minLevel: 3, equipment: 2, load: 11 },
  { code: "E11", name: "KettlebellSwing", focus: "cardio", minLevel: 2, equipment: 1, load: 9 },
  { code: "E12", name: "YogaFlow", focus: "mobility", minLevel: 1, equipment: 0, load: 4 },
  { code: "E13", name: "HipMobility", focus: "mobility", minLevel: 1, equipment: 0, load: 3 },
  { code: "E14", name: "Cycling", focus: "cardio", minLevel: 1, equipment: 1, load: 6 },
  { code: "E15", name: "PullUp", focus: "strength", minLevel: 3, equipment: 1, load: 10 },
  { code: "E16", name: "Stretch", focus: "mobility", minLevel: 1, equipment: 0, load: 2 },
];
const BY_CODE = Object.fromEntries(CATALOG.map((exercise) => [exercise.code, exercise]));

function createUser(userId, level, goal, days, minutes, equipment, adherence = 0) {
  return {
    userId,
    level,
    goal,
    days,
    minutes,
    equipment,
    adherence,
    revision: 1,
    plan: null,
  };
}

function createSession(day, minutes, load, routine) {
  return { day, minutes, load, routine };
}

function createPlan(planId, revision) {
  return {
    planId,
    revision,
    sessions: [],
    restDays: 0,
    weeklyMinutes: 0,
    totalLoad: 0,
  };
}

function seedOf(userId) {
  let total = 0;
  for (const ch of userId) {
    total += ch.charCodeAt(0);
  }
  return total % 16;
}

function eligibleExercises(goal, level, equipment) {
  const rank = EQUIP_RANK[equipment];
  return GOAL_POOLS[goal]
    .map((code) => BY_CODE[code])
    .filter((exercise) => exercise.minLevel <= level && exercise.equipment <= rank);
}

module.exports = { GOALS, EQUIPMENTS, EQUIP_RANK, GOAL_POOLS, CATALOG, BY_CODE,
  createUser, createSession, createPlan, seedOf, eligibleExercises };
