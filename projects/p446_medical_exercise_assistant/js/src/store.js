"use strict";

function createStore() {
  return {
    exercises: new Map(),
    prescriptions: new Map(),
    history: [],
  };
}

function findExercise(store, exerciseId) {
  return store.exercises.get(exerciseId) || null;
}

function insertExercise(store, exercise) {
  store.exercises.set(exercise.id, exercise);
}

function removeExercise(store, exerciseId) {
  const exercise = store.exercises.get(exerciseId);
  if (exercise === undefined) {
    return null;
  }
  store.exercises.delete(exerciseId);
  return exercise;
}

function findPrescription(store, patient, exerciseId) {
  const bucket = store.prescriptions.get(patient);
  if (bucket === undefined) {
    return null;
  }
  return bucket.get(exerciseId) || null;
}

function insertPrescription(store, patient, record) {
  let bucket = store.prescriptions.get(patient);
  if (bucket === undefined) {
    bucket = new Map();
    store.prescriptions.set(patient, bucket);
  }
  bucket.set(record.exerciseId, record);
}

function removePrescription(store, patient, exerciseId) {
  const bucket = store.prescriptions.get(patient);
  if (bucket === undefined) {
    return null;
  }
  const record = bucket.get(exerciseId);
  if (record === undefined) {
    return null;
  }
  bucket.delete(exerciseId);
  if (bucket.size === 0) {
    store.prescriptions.delete(patient);
  }
  return record;
}

function patientPrescriptions(store, patient) {
  return store.prescriptions.get(patient) || new Map();
}

function patientCount(store) {
  let total = 0;
  for (const bucket of store.prescriptions.values()) {
    if (bucket.size > 0) {
      total += 1;
    }
  }
  return total;
}

function sessionCount(store) {
  let total = 0;
  for (const bucket of store.prescriptions.values()) {
    for (const record of bucket.values()) {
      total += record.sessions;
    }
  }
  return total;
}

module.exports = {
  createStore,
  findExercise,
  insertExercise,
  removeExercise,
  findPrescription,
  insertPrescription,
  removePrescription,
  patientPrescriptions,
  patientCount,
  sessionCount,
};
