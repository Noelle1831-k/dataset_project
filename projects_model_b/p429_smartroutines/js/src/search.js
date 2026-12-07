"use strict";

const { DomainError } = require("./domain");
const lex = require("./lexer");

function filterExercises(registry, args) {
  const muscle = lex.parseEnum(args[0], lex.MUSCLES);
  if (muscle === undefined) throw new DomainError("TYPE");
  const parsed = lex.parseIntToken(args[1]);
  if (!parsed.ok) throw new DomainError("TYPE");
  if (!lex.inRange(parsed.value, 1, 120)) throw new DomainError("RANGE");
  return registry.exercisesFor(muscle, parsed.value);
}

function leaderboardRows(registry, args) {
  const parsed = lex.parseIntToken(args[0]);
  if (!parsed.ok) throw new DomainError("TYPE");
  if (!lex.inRange(parsed.value, 1, 10)) throw new DomainError("RANGE");
  const totals = registry.totalsByUser();
  const rows = [];
  totals.forEach((cell, uid) => {
    rows.push({ uid, score: cell.score, minutes: cell.minutes, logs: cell.logs });
  });
  rows.sort((a, b) => {
    if (a.score !== b.score) return b.score - a.score;
    if (a.minutes !== b.minutes) return b.minutes - a.minutes;
    return a.uid < b.uid ? -1 : a.uid > b.uid ? 1 : 0;
  });
  return { k: parsed.value, rows: rows.slice(0, parsed.value) };
}

function focusMuscle(registry, uid) {
  const loads = new Map();
  registry.userRoutines(uid).forEach((routine) => {
    routine.entries.forEach((exId) => {
      const exercise = registry.exercises.get(exId);
      if (exercise === undefined) return;
      const gain = exercise.minutes * exercise.intensity;
      loads.set(exercise.muscle, (loads.get(exercise.muscle) || 0) + gain);
    });
  });
  let focus = "none";
  let bestLoad = -1;
  loads.forEach((load, muscle) => {
    if (load > bestLoad || (load === bestLoad && muscle < focus)) {
      focus = muscle;
      bestLoad = load;
    }
  });
  return focus;
}

module.exports = { filterExercises, leaderboardRows, focusMuscle };
