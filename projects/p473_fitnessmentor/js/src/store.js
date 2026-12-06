"use strict";

const MAX_EXERCISES = 256;
const MAX_MEMBERS = 128;
const MAX_SESSIONS = 4096;
const MAX_UNDO = 256;
const PLAN_LIMIT = 8;

function createStore() {
  return {
    exercises: Object.create(null),
    members: Object.create(null),
    sessions: [],
    undo: [],
    sequence: 0,
  };
}

function nextSequence(store) {
  store.sequence += 1;
  return store.sequence;
}

function makeExercise(store, exId, name, muscle, equip, minutes, intensity) {
  return {
    id: exId,
    name: name,
    muscle: muscle,
    equip: equip,
    minutes: minutes,
    intensity: intensity,
    seq: nextSequence(store),
  };
}

function makeMember(store, memberId, name, goal, level, equipMask) {
  return {
    id: memberId,
    name: name,
    goal: goal,
    level: level,
    equip: equipMask,
    budget: 0,
    hasBudget: false,
    seq: nextSequence(store),
  };
}

function findExercise(store, exId) {
  const record = store.exercises[exId];
  if (record === undefined) {
    return null;
  }
  return record;
}

function findMember(store, memberId) {
  const record = store.members[memberId];
  if (record === undefined) {
    return null;
  }
  return record;
}

function exerciseCount(store) {
  return Object.keys(store.exercises).length;
}

function memberCount(store) {
  return Object.keys(store.members).length;
}

function sessionsFor(store, memberId) {
  const out = [];
  for (let i = 0; i < store.sessions.length; i += 1) {
    if (store.sessions[i].member === memberId) {
      out.push(store.sessions[i]);
    }
  }
  return out;
}

function countReferences(store, exId) {
  let total = 0;
  for (let i = 0; i < store.sessions.length; i += 1) {
    if (store.sessions[i].exercise === exId) {
      total += 1;
    }
  }
  return total;
}

module.exports = {
  MAX_EXERCISES,
  MAX_MEMBERS,
  MAX_SESSIONS,
  MAX_UNDO,
  PLAN_LIMIT,
  createStore,
  makeExercise,
  makeMember,
  findExercise,
  findMember,
  exerciseCount,
  memberCount,
  sessionsFor,
  countReferences,
};
