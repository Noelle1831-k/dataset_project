"use strict";

const lex = require("./lexer");

const MAX_ENTRIES = 6;
const GOAL_MUSCLES = {
  strength: ["legs", "arms", "back"],
  cardio: ["cardio", "legs"],
  mobility: ["core", "back"]
};

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function intField(text, low, high) {
  const parsed = lex.parseIntToken(text);
  if (!parsed.ok) throw new DomainError("TYPE");
  if (!lex.inRange(parsed.value, low, high)) throw new DomainError("RANGE");
  return parsed.value;
}

function buildExercise(args) {
  const exId = lex.parseId(args[0]);
  const name = lex.parseName(args[1]);
  const muscle = lex.parseEnum(args[2], lex.MUSCLES);
  if (exId === undefined || name === undefined || muscle === undefined) {
    throw new DomainError("TYPE");
  }
  const minutes = intField(args[3], 1, 120);
  const intensity = intField(args[4], 1, 5);
  const equip = lex.parseEnum(args[5], lex.EQUIPS);
  if (equip === undefined) throw new DomainError("TYPE");
  return { exId, name, muscle, minutes, intensity, equip };
}

function buildUpdate(args) {
  const exId = lex.parseId(args[0]);
  if (exId === undefined) throw new DomainError("TYPE");
  return {
    exId,
    minutes: intField(args[1], 1, 120),
    intensity: intField(args[2], 1, 5),
    equip: equipField(args[3])
  };
}

function equipField(text) {
  const equip = lex.parseEnum(text, lex.EQUIPS);
  if (equip === undefined) throw new DomainError("TYPE");
  return equip;
}

function buildProfile(args) {
  const uid = lex.parseId(args[0]);
  if (uid === undefined) throw new DomainError("TYPE");
  const level = intField(args[1], 1, 5);
  const goal = lex.parseEnum(args[2], lex.GOALS);
  if (goal === undefined) throw new DomainError("TYPE");
  return {
    uid,
    level,
    goal,
    minutes: intField(args[3], 10, 600),
    equip: equipField(args[4])
  };
}

function buildLogArgs(args) {
  const uid = lex.parseId(args[0]);
  const rid = lex.parseId(args[1]);
  if (uid === undefined || rid === undefined) throw new DomainError("TYPE");
  return { uid, rid, minutes: intField(args[2], 1, 300), effort: intField(args[3], 1, 5) };
}

function targetIntensity(profile) {
  if (profile.goal === "strength") return profile.level;
  if (profile.goal === "cardio") return Math.min(5, profile.level + 1);
  return 2;
}

function rankCandidates(library, profile) {
  const wanted = GOAL_MUSCLES[profile.goal];
  const limit = Math.min(5, profile.level + 1);
  const target = targetIntensity(profile);
  const eligible = library.filter((ex) =>
    (ex.equip === "none" || ex.equip === profile.equip) && ex.intensity <= limit);
  eligible.sort((a, b) => {
    const ga = wanted.indexOf(a.muscle) >= 0 ? 0 : 1;
    const gb = wanted.indexOf(b.muscle) >= 0 ? 0 : 1;
    if (ga !== gb) return ga - gb;
    const da = Math.abs(a.intensity - target);
    const db = Math.abs(b.intensity - target);
    if (da !== db) return da - db;
    if (a.minutes !== b.minutes) return a.minutes - b.minutes;
    return a.exId < b.exId ? -1 : a.exId > b.exId ? 1 : 0;
  });
  return eligible;
}

function buildRoutine(rid, profile, library) {
  const eligible = rankCandidates(library, profile);
  if (eligible.length === 0) throw new DomainError("NOEXERCISE");
  const picked = [];
  const loads = {};
  let total = 0;
  for (const ex of eligible) {
    if (picked.length >= MAX_ENTRIES) break;
    if (total + ex.minutes > profile.minutes) continue;
    picked.push(ex.exId);
    total += ex.minutes;
    loads[ex.muscle] = (loads[ex.muscle] || 0) + ex.minutes * ex.intensity;
  }
  if (picked.length === 0) throw new DomainError("RANGE");
  let focus = "";
  let bestLoad = -1;
  Object.keys(loads).forEach((muscle) => {
    const load = loads[muscle];
    if (load > bestLoad || (load === bestLoad && (focus === "" || muscle < focus))) {
      focus = muscle;
      bestLoad = load;
    }
  });
  const load = Object.keys(loads).reduce((acc, muscle) => acc + loads[muscle], 0);
  return { rid, uid: profile.uid, entries: picked, minutes: total, load, focus };
}

module.exports = { DomainError, buildExercise, buildUpdate, buildProfile, buildLogArgs, buildRoutine };
