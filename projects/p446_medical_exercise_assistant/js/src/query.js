"use strict";

function matchingExercises(store, condition = null) {
  const selected = [];
  for (const exercise of store.exercises.values()) {
    if (condition === null || exercise.condition === condition) {
      selected.push(exercise);
    }
  }
  selected.sort((left, right) => {
    if (left.name < right.name) {
      return -1;
    }
    if (left.name > right.name) {
      return 1;
    }
    return left.id - right.id;
  });
  return selected;
}

function formatExercise(exercise) {
  return `EX ${exercise.id} ${exercise.name} ${exercise.condition} ${exercise.difficulty} ${exercise.targetReps} ${exercise.targetMinutes}`;
}

function listExercises(store, condition = null) {
  const lines = [];
  for (const exercise of matchingExercises(store, condition)) {
    lines.push(formatExercise(exercise));
  }
  return lines;
}

function prescriptionCount(store) {
  let total = 0;
  for (const bucket of store.prescriptions.values()) {
    total += bucket.size;
  }
  return total;
}

function patientExists(store, patient) {
  const bucket = store.prescriptions.get(patient);
  return bucket !== undefined && bucket.size > 0;
}

module.exports = {
  matchingExercises,
  formatExercise,
  listExercises,
  prescriptionCount,
  patientExists,
};
