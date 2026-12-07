"use strict";

const { InputError, decodeChoice } = require("./lexer");

const GOALS = ["WL", "MG", "EN"];
const LEVEL_MIN = 1;
const LEVEL_MAX = 5;
const EQUIP_MIN = 0;
const EQUIP_MAX = 31;
const ALERT_LOAD = 600;
const GOAL_ORDER = {
  WL: ["CARDIO", "FULL", "CORE", "LEGS", "CHEST", "BACK"],
  MG: ["CHEST", "BACK", "LEGS", "CORE", "FULL", "CARDIO"],
  EN: ["CARDIO", "FULL", "LEGS", "BACK", "CORE", "CHEST"],
};

function exercise(exId, muscle, intensity, equipment, goals) {
  return { exId, muscle, intensity, equipment, goals };
}

const EXERCISES = [
  exercise("E01", "CARDIO", 1, 0, ["WL", "EN"]),
  exercise("E02", "CARDIO", 2, 4, ["WL", "EN"]),
  exercise("E03", "CARDIO", 3, 4, ["EN", "WL"]),
  exercise("E04", "LEGS", 3, 0, ["WL", "EN", "MG"]),
  exercise("E05", "LEGS", 5, 8, ["MG"]),
  exercise("E06", "CHEST", 2, 0, ["MG", "EN"]),
  exercise("E07", "CHEST", 4, 1, ["MG"]),
  exercise("E08", "BACK", 3, 2, ["MG", "WL"]),
  exercise("E09", "BACK", 4, 2, ["MG", "EN"]),
  exercise("E10", "CORE", 2, 16, ["WL", "EN", "MG"]),
  exercise("E11", "CORE", 1, 0, ["WL", "MG"]),
  exercise("E12", "FULL", 1, 16, ["WL", "EN"]),
  exercise("E13", "FULL", 3, 1, ["WL", "EN"]),
];
const EX_BY_ID = new Map(EXERCISES.map((item) => [item.exId, item]));

function validateGoal(token) {
  return decodeChoice(token, GOALS, "goal");
}

function validateLevel(value) {
  if (value < LEVEL_MIN || value > LEVEL_MAX) {
    throw new InputError("DOMAIN", "level");
  }
  return value;
}

function validateEquipment(value) {
  if (value < EQUIP_MIN || value > EQUIP_MAX) {
    throw new InputError("DOMAIN", "equipment");
  }
  return value;
}

function buildUser(uid, goalToken, level, equipment) {
  return {
    uid,
    goal: validateGoal(goalToken),
    level: validateLevel(level),
    equipment: validateEquipment(equipment),
    totalLoad: 0,
    sessions: 0,
    entries: [],
  };
}

function goalRank(goal, muscle) {
  const order = GOAL_ORDER[goal] || GOAL_ORDER.WL;
  const index = order.indexOf(muscle);
  return index < 0 ? order.length + 1 : index + 1;
}

function exerciseById(exId) {
  return EX_BY_ID.get(exId);
}

function loadFor(item, minutes, rpe) {
  return Math.floor((minutes * rpe * (10 + 2 * item.intensity)) / 10);
}

module.exports = {
  ALERT_LOAD,
  EXERCISES,
  validateGoal,
  validateLevel,
  validateEquipment,
  buildUser,
  goalRank,
  exerciseById,
  loadFor,
};
