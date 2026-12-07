"use strict";

const { DomainError } = require("./domain");

function createRegistry() {
  const exercises = new Map();
  const profiles = new Map();
  const routines = new Map();
  const logs = [];

  function exerciseCount() {
    return exercises.size;
  }

  function logCount() {
    return logs.length;
  }

  function snapshot() {
    return {
      exercises: new Map(exercises),
      profiles: new Map(profiles),
      routines: new Map(routines),
      logs: logs.slice()
    };
  }

  function restore(state) {
    exercises.clear();
    state.exercises.forEach((value, key) => exercises.set(key, value));
    profiles.clear();
    state.profiles.forEach((value, key) => profiles.set(key, value));
    routines.clear();
    state.routines.forEach((value, key) => routines.set(key, value));
    logs.length = 0;
    state.logs.forEach((entry) => logs.push(entry));
  }

  function addExercise(exercise) {
    if (exercises.has(exercise.exId)) throw new DomainError("DUP");
    exercises.set(exercise.exId, exercise);
    return exercises.size;
  }

  function updateExercise(exId, patch) {
    const current = exercises.get(exId);
    if (current === undefined) throw new DomainError("NOTFOUND");
    const saved = {
      exId: current.exId, name: current.name, muscle: current.muscle,
      minutes: patch.minutes, intensity: patch.intensity, equip: patch.equip
    };
    exercises.set(exId, saved);
    return saved;
  }

  function putProfile(profile) {
    profiles.set(profile.uid, profile);
  }

  function getProfile(uid) {
    const profile = profiles.get(uid);
    if (profile === undefined) throw new DomainError("NOPROFILE");
    return profile;
  }

  function addRoutine(routine) {
    if (routines.has(routine.rid)) throw new DomainError("DUP");
    routines.set(routine.rid, routine);
  }

  function getRoutine(rid) {
    const routine = routines.get(rid);
    if (routine === undefined) throw new DomainError("NOTFOUND");
    return routine;
  }

  function addLog(entry) {
    logs.push(entry);
  }

  function userLogs(uid) {
    return logs.filter((entry) => entry.uid === uid);
  }

  function userRoutines(uid) {
    const picked = [];
    routines.forEach((routine) => {
      if (routine.uid === uid) picked.push(routine);
    });
    return picked;
  }

  function exercisesFor(muscle, maxmin) {
    const picked = [];
    exercises.forEach((ex) => {
      if (ex.muscle === muscle && ex.minutes <= maxmin) picked.push(ex);
    });
    picked.sort((a, b) => (a.minutes !== b.minutes ? a.minutes - b.minutes
      : a.exId < b.exId ? -1 : a.exId > b.exId ? 1 : 0));
    return picked;
  }

  function totalsByUser() {
    const totals = new Map();
    logs.forEach((entry) => {
      const cell = totals.get(entry.uid) || { score: 0, minutes: 0, logs: 0 };
      cell.score += entry.score;
      cell.minutes += entry.minutes;
      cell.logs += 1;
      totals.set(entry.uid, cell);
    });
    return totals;
  }

  return {
    exercises, profiles, routines, logs,
    exerciseCount, logCount, snapshot, restore, addExercise, updateExercise,
    putProfile, getProfile, addRoutine, getRoutine, addLog, userLogs,
    userRoutines, exercisesFor, totalsByUser
  };
}

module.exports = { createRegistry };
