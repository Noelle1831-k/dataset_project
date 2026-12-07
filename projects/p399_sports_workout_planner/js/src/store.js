"use strict";

const MAX_EXERCISES = 500;

function blankState() {
  return {
    ready: false,
    sport: "",
    goal: "",
    target: 0,
    exercises: [],
    history: [],
  };
}

function createRecord(exId, kind, setsCount, reps, load, duration) {
  return {
    id: exId,
    type: kind,
    sets: setsCount,
    reps: reps,
    load: load,
    duration: duration,
    sessions: 0,
    totalReps: 0,
    rpeMax: 0,
  };
}

function lookup(state, exId) {
  for (let index = 0; index < state.exercises.length; index += 1) {
    if (state.exercises[index].id === exId) {
      return state.exercises[index];
    }
  }
  return null;
}

function insert(state, record) {
  if (state.exercises.length >= MAX_EXERCISES) {
    return false;
  }
  state.exercises.push(record);
  return true;
}

function deleteExercise(state, exId) {
  for (let index = 0; index < state.exercises.length; index += 1) {
    if (state.exercises[index].id === exId) {
      return state.exercises.splice(index, 1)[0];
    }
  }
  return null;
}

function clone(record) {
  if (record === null || record === undefined) {
    return null;
  }
  return Object.assign({}, record);
}

function restore(target, snapshot) {
  target.type = snapshot.type;
  target.sets = snapshot.sets;
  target.reps = snapshot.reps;
  target.load = snapshot.load;
  target.duration = snapshot.duration;
  target.sessions = snapshot.sessions;
  target.totalReps = snapshot.totalReps;
  target.rpeMax = snapshot.rpeMax;
}

function compareIds(left, right) {
  if (left.id < right.id) {
    return -1;
  }
  if (left.id > right.id) {
    return 1;
  }
  return 0;
}

function sortedRecords(state) {
  return state.exercises.slice().sort(compareIds);
}

module.exports = {
  MAX_EXERCISES, blankState, createRecord, lookup, insert,
  deleteExercise, clone, restore, compareIds, sortedRecords,
};
