/** Domain constants, entity shapes and invariant-aware builders. */
"use strict";

const SPORTS = ["RUN", "SWIM", "CYCLE", "ROW"];
const EQUIPMENT = ["NONE", "BASIC", "ADVANCED"];
const GOALS = ["ENDURANCE", "SPEED", "STRENGTH", "RECOVERY"];
const PENDING = "PENDING";
const COMPLETED = "COMPLETED";
const SET_BASE = { ENDURANCE: 3, SPEED: 4, STRENGTH: 5, RECOVERY: 2 };
const REP_BASE = { ENDURANCE: 12, SPEED: 8, STRENGTH: 6, RECOVERY: 10 };
const EQUIP_LEVEL = { NONE: 0, BASIC: 1, ADVANCED: 2 };

function validAthleteId(value) {
  return /^[A-Za-z][A-Za-z0-9_]{0,15}$/.test(value);
}

function equipmentBonus(equipment) {
  const level = EQUIP_LEVEL[equipment] || 0;
  return { sets: level, reps: level * 2 };
}

function createAthlete(athleteId, sport, equipment) {
  if (!SPORTS.includes(sport) || !EQUIPMENT.includes(equipment)) {
    return null;
  }
  return {
    athleteId,
    sport,
    equipment,
    total: 0,
    fatigue: 0,
    completed: 0,
  };
}

function planTarget(minutes, readiness) {
  return Math.floor(minutes * (readiness + 20) / 10);
}

function createPlan(planId, athleteId, goal, readiness, minutes, equipment) {
  if (!GOALS.includes(goal) || !EQUIPMENT.includes(equipment)) {
    return null;
  }
  const bonus = equipmentBonus(equipment);
  return {
    planId,
    athleteId,
    goal,
    sets: SET_BASE[goal] + bonus.sets,
    reps: REP_BASE[goal] + bonus.reps,
    target: planTarget(minutes, readiness),
    status: PENDING,
    score: 0,
  };
}

function createSnapshot(athlete, planId) {
  return {
    athleteId: athlete.athleteId,
    planId,
    total: athlete.total,
    fatigue: athlete.fatigue,
    completed: athlete.completed,
    used: false,
  };
}

module.exports = {
  SPORTS, EQUIPMENT, GOALS, PENDING, COMPLETED,
  validAthleteId, equipmentBonus, createAthlete, planTarget,
  createPlan, createSnapshot,
};
