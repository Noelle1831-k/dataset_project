"use strict";

function makeStore() {
  return {
    profiles: new Map(),
    exercises: new Map(),
    logs: [],
    history: [],
  };
}

function findProfile(store, uid) {
  const found = store.profiles.get(uid);
  return found === undefined ? null : found;
}

function findExercise(store, eid) {
  const found = store.exercises.get(eid);
  return found === undefined ? null : found;
}

function requireProfile(store, uid) {
  const profile = findProfile(store, uid);
  if (profile === null) {
    return [null, "USER_NOT_FOUND"];
  }
  return [profile, null];
}

function requireExercise(store, eid) {
  const exercise = findExercise(store, eid);
  if (exercise === null) {
    return [null, "EXERCISE_NOT_FOUND"];
  }
  return [exercise, null];
}

function putProfile(store, uid, profile) {
  store.profiles.set(uid, profile);
}

function putExercise(store, exercise) {
  store.exercises.set(exercise.eid, exercise);
}

function allExercises(store) {
  return Array.from(store.exercises.values());
}

function appendLog(store, log) {
  store.logs.push(log);
}

function removeMatchingLog(store, wanted) {
  let index = store.logs.length - 1;
  while (index >= 0) {
    const entry = store.logs[index];
    if (entry.uid === wanted.uid && entry.eid === wanted.eid &&
        entry.day === wanted.day && entry.minutes === wanted.minutes) {
      store.logs.splice(index, 1);
      return true;
    }
    index -= 1;
  }
  return false;
}

module.exports = {
  makeStore,
  findProfile,
  findExercise,
  requireProfile,
  requireExercise,
  putProfile,
  putExercise,
  allExercises,
  appendLog,
  removeMatchingLog,
};
