"use strict";

const STATUS = Object.freeze({
  OK: 0,
  BAD_ARG: 1,
  NOT_FOUND: 2,
  EMPTY: 3,
  STATE: 4,
});

const SORT_KEYS = Object.freeze(["id", "level", "impact"]);
const ALERT_PAIN = "PAIN";
const ALERT_ADHERENCE = "ADHERENCE";
const ALERT_COMPLETION = "COMPLETION";

function cloneExercise(item) {
  return { exId: item.exId, name: item.name, condition: item.condition,
    level: item.level, reps: item.reps, hold: item.hold, impact: item.impact };
}

function makeExercise(exId, name, condition, level, reps, hold, impact) {
  if (!exId || !condition || level < 1 || level > 5) return null;
  if (reps < 1 || reps > 50 || hold < 0 || hold > 60) return null;
  if (impact < 0 || impact > 100) return null;
  return { exId, name: name || exId, condition, level, reps, hold, impact };
}

function clonePlan(plan) {
  return { patient: plan.patient, exId: plan.exId, days: plan.days,
    goal: plan.goal };
}

function cloneSession(session) {
  return { patient: session.patient, exId: session.exId, reps: session.reps,
    pain: session.pain, adherence: session.adherence };
}

function sessionStatus(reps, pain, adherence) {
  if (reps < 0 || pain < 0 || adherence < 0) return STATUS.BAD_ARG;
  if (pain >= 7 || adherence < 60) return STATUS.STATE;
  return STATUS.OK;
}

module.exports = { STATUS, SORT_KEYS, ALERT_PAIN, ALERT_ADHERENCE,
  ALERT_COMPLETION, cloneExercise, makeExercise, clonePlan, cloneSession,
  sessionStatus };
