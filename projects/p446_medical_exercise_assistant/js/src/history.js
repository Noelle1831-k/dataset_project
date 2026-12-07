"use strict";

const MAX_HISTORY = 256;

function cloneExercises(store) {
  const copied = new Map();
  for (const [key, value] of store.exercises.entries()) {
    copied.set(key, { ...value });
  }
  return copied;
}

function clonePrescriptions(store) {
  const copied = new Map();
  for (const [patient, bucket] of store.prescriptions.entries()) {
    const nested = new Map();
    for (const [key, value] of bucket.entries()) {
      nested.set(key, { ...value });
    }
    copied.set(patient, nested);
  }
  return copied;
}

function capture(store, action) {
  if (store.history.length >= MAX_HISTORY) {
    store.history.shift();
  }
  store.history.push({
    action,
    exercises: cloneExercises(store),
    prescriptions: clonePrescriptions(store),
  });
}

function undo(store) {
  if (store.history.length === 0) {
    return null;
  }
  const frame = store.history.pop();
  store.exercises = frame.exercises;
  store.prescriptions = frame.prescriptions;
  return frame.action;
}

module.exports = { MAX_HISTORY, capture, undo };
