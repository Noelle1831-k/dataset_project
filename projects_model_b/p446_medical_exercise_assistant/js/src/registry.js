"use strict";

const domain = require("./domain");

function createRegistry() {
  const exercises = new Map();
  const plans = new Map();
  const sessions = new Map();
  let totalSessions = 0;

  function addExercise(item) {
    exercises.set(item.exId, item);
  }

  function getExercise(exId) {
    return exercises.get(exId) || null;
  }

  function addPlan(plan) {
    plans.set(plan.patient, plan);
  }

  function getPlan(patient) {
    return plans.get(patient) || null;
  }

  function addSession(session) {
    let bucket = sessions.get(session.patient);
    if (bucket === undefined) {
      bucket = [];
      sessions.set(session.patient, bucket);
    }
    bucket.push(session);
    totalSessions += 1;
  }

  function sessionsFor(patient) {
    return sessions.get(patient) || [];
  }

  function snapshot() {
    const exerciseCopy = new Map();
    for (const [key, item] of exercises) {
      exerciseCopy.set(key, domain.cloneExercise(item));
    }
    const planCopy = new Map();
    for (const [key, plan] of plans) planCopy.set(key, domain.clonePlan(plan));
    const sessionCopy = new Map();
    for (const [key, values] of sessions) {
      sessionCopy.set(key, values.map(domain.cloneSession));
    }
    return { exercises: exerciseCopy, plans: planCopy,
      sessions: sessionCopy, totalSessions };
  }

  function restore(frame) {
    exercises.clear();
    for (const [key, item] of frame.exercises) {
      exercises.set(key, domain.cloneExercise(item));
    }
    plans.clear();
    for (const [key, plan] of frame.plans) plans.set(key, domain.clonePlan(plan));
    sessions.clear();
    for (const [key, values] of frame.sessions) {
      sessions.set(key, values.map(domain.cloneSession));
    }
    totalSessions = frame.totalSessions;
  }

  return { exercises, plans, sessions, addExercise, getExercise, addPlan,
    getPlan, addSession, sessionsFor, snapshot, restore,
    exerciseCount: () => exercises.size, patientCount: () => plans.size,
    totalSessions: () => totalSessions };
}

module.exports = { createRegistry };
