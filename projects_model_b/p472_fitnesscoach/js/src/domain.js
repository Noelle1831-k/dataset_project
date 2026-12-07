"use strict";
const lexer = require("./lexer");

const MUSCLES = Object.freeze(["CHEST", "BACK", "LEGS", "CORE", "ARMS", "CARDIO"]);
const GOALS = Object.freeze(["STRENGTH", "FATLOSS", "ENDURANCE", "MOBILITY"]);
const EQUIPS = Object.freeze(["NONE", "DB", "BAR", "MACH", "CARDIO"]);
const CLIENT_EQUIPS = Object.freeze([...EQUIPS, "ANY"]);
const FOCUS = Object.freeze({
  STRENGTH: ["CHEST", "BACK", "LEGS", "ARMS"],
  FATLOSS: ["CARDIO", "LEGS", "CORE"],
  ENDURANCE: ["CARDIO", "LEGS", "CORE"],
  MOBILITY: ["CORE", "BACK", "LEGS"],
});
const PRESCRIBE = Object.freeze({
  STRENGTH: [4, 8], FATLOSS: [3, 15], ENDURANCE: [3, 20], MOBILITY: [2, 12],
});
const MAX_SESSIONS = 64;

function buildExercise(pairs) {
  lexer.requireKeys(pairs, ["id", "name", "muscle", "level", "equip", "dur"]);
  const name = pairs.name;
  if (!/^[A-Za-z0-9]{1,20}$/.test(name)) throw new lexer.CliError("BAD_ARG");
  return {
    id: lexer.asId(pairs, "id"),
    name,
    muscle: lexer.asEnum(pairs, "muscle", MUSCLES),
    level: lexer.asInt(pairs, "level", 1, 5),
    equip: lexer.asEnum(pairs, "equip", EQUIPS),
    dur: lexer.asInt(pairs, "dur", 5, 90),
  };
}

function buildClient(pairs) {
  lexer.requireKeys(pairs, ["id", "goal", "level", "equip", "minutes"]);
  const muscles = {};
  for (const muscle of MUSCLES) muscles[muscle] = 0;
  return {
    id: lexer.asId(pairs, "id"),
    goal: lexer.asEnum(pairs, "goal", GOALS),
    level: lexer.asInt(pairs, "level", 1, 5),
    equip: lexer.asEnum(pairs, "equip", CLIENT_EQUIPS),
    minutes: lexer.asInt(pairs, "minutes", 15, 120),
    sessions: [],
    count: 0,
    total: 0,
    best: 0,
    muscles,
    plan: null,
  };
}

function compatible(client, exercise) {
  if (exercise.level > client.level) return false;
  return exercise.equip === "NONE" || client.equip === "ANY" || exercise.equip === client.equip;
}

function cloneClient(client) {
  return { ...client, sessions: client.sessions.slice(), muscles: { ...client.muscles } };
}

module.exports = {
  MUSCLES, GOALS, EQUIPS, CLIENT_EQUIPS, FOCUS, PRESCRIBE, MAX_SESSIONS,
  buildExercise, buildClient, compatible, cloneClient,
};
