"use strict";

const history = require("./history");
const data = require("./store");

function addExercise(store, record) {
  if (data.findExercise(store, record.id) !== null) {
    return "ERR EXISTS";
  }
  history.capture(store, "ADD");
  data.insertExercise(store, record);
  return `OK ADD ${record.id}`;
}

function updateExercise(store, exerciseId, difficulty, reps, minutes) {
  const exercise = data.findExercise(store, exerciseId);
  if (exercise === null) {
    return "ERR NOT_FOUND";
  }
  history.capture(store, "UPDATE");
  exercise.difficulty = difficulty;
  exercise.targetReps = reps;
  exercise.targetMinutes = minutes;
  return `OK UPDATE ${exerciseId}`;
}

function deleteExercise(store, exerciseId) {
  if (data.findExercise(store, exerciseId) === null) {
    return "ERR NOT_FOUND";
  }
  history.capture(store, "DELETE");
  let removed = 0;
  for (const patient of Array.from(store.prescriptions.keys())) {
    if (data.removePrescription(store, patient, exerciseId) !== null) {
      removed += 1;
    }
  }
  data.removeExercise(store, exerciseId);
  return `OK DELETE ${exerciseId} ${removed}`;
}

function prescribe(store, patient, exerciseId, weeklyTarget) {
  if (data.findExercise(store, exerciseId) === null) {
    return "ERR NOT_FOUND";
  }
  if (data.findPrescription(store, patient, exerciseId) !== null) {
    return "ERR DUPLICATE";
  }
  history.capture(store, "PRESCRIBE");
  const record = {
    exerciseId,
    weeklyTarget,
    sessions: 0,
    totalReps: 0,
    totalMinutes: 0,
  };
  data.insertPrescription(store, patient, record);
  return `OK PRESCRIBE ${patient} ${exerciseId}`;
}

function logSession(store, patient, exerciseId, reps, minutes) {
  const record = data.findPrescription(store, patient, exerciseId);
  if (record === null) {
    return "ERR NOT_FOUND";
  }
  history.capture(store, "LOG");
  record.sessions += 1;
  record.totalReps += reps;
  record.totalMinutes += minutes;
  return `OK LOG ${patient} ${exerciseId}`;
}

module.exports = {
  addExercise,
  updateExercise,
  deleteExercise,
  prescribe,
  logSession,
};
