"use strict";

const query = require("./query");

function cappedPercent(numerator, denominator) {
  if (denominator <= 0) {
    return 0;
  }
  if (numerator >= denominator) {
    return 100;
  }
  return Math.floor((numerator * 100) / denominator);
}

function metrics(record, exercise) {
  const sessions = record.sessions;
  const completion = cappedPercent(sessions, record.weeklyTarget);
  let form = 0;
  let duration = 0;
  if (sessions > 0) {
    form = cappedPercent(record.totalReps, sessions * exercise.targetReps);
    duration = cappedPercent(record.totalMinutes, sessions * exercise.targetMinutes);
  }
  const score = Math.floor(
    (completion * 50 + form * 30 + duration * 20) / 100
  );
  return { completion, form, duration, score };
}

function compareCandidates(left, right) {
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.completion !== right.completion) {
    return right.completion - left.completion;
  }
  if (left.form !== right.form) {
    return right.form - left.form;
  }
  return left.exerciseId - right.exerciseId;
}

function rankPatient(store, patient) {
  if (!query.patientExists(store, patient)) {
    return { error: "ERR NO_PATIENT", lines: [] };
  }
  const candidates = [];
  for (const [exerciseId, record] of store.prescriptions.get(patient).entries()) {
    const exercise = store.exercises.get(exerciseId);
    if (exercise === undefined) {
      continue;
    }
    const values = metrics(record, exercise);
    candidates.push({
      exerciseId,
      name: exercise.name,
      ...values,
    });
  }
  if (candidates.length === 0) {
    return { error: "ERR NO_PRESCRIPTIONS", lines: [] };
  }
  candidates.sort(compareCandidates);
  const lines = [];
  let position = 1;
  for (const item of candidates) {
    lines.push(
      `RANK ${position} ${item.exerciseId} ${item.name} ${item.score} ` +
      `${item.completion} ${item.form} ${item.duration}`
    );
    position += 1;
  }
  return { error: null, lines };
}

module.exports = { cappedPercent, metrics, rankPatient };
