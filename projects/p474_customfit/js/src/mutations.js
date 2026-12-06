"use strict";

const history = require("./history");
const storelib = require("./store");

function saveProfile(store, spec) {
  const old = storelib.findProfile(store, spec.uid);
  const existed = old !== null;
  history.recordProfile(store, spec.uid, existed, old);
  storelib.putProfile(store, spec.uid, {
    uid: spec.uid,
    level: spec.level,
    goal: spec.goal,
    minutes: spec.minutes,
  });
  return [spec.uid, null];
}

function addExercise(store, spec) {
  if (storelib.findExercise(store, spec.eid) !== null) {
    return [null, "DUP_EXERCISE"];
  }
  history.recordAdd(store, spec.eid);
  storelib.putExercise(store, { ...spec });
  return [spec.eid, null];
}

function logSession(store, spec) {
  const [profile, profileError] = storelib.requireProfile(store, spec.uid);
  if (profileError !== null) {
    return [null, profileError];
  }
  const [exercise, exerciseError] = storelib.requireExercise(store, spec.eid);
  if (exerciseError !== null) {
    return [null, exerciseError];
  }
  const log = {
    uid: profile.uid,
    eid: exercise.eid,
    day: spec.day,
    minutes: spec.minutes,
  };
  history.recordLog(store, log);
  storelib.appendLog(store, log);
  return [log, null];
}

module.exports = { saveProfile, addExercise, logSession };
