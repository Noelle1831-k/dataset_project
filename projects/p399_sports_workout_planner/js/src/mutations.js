"use strict";

const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const ranking = require("./ranking");

function initPlanner(state, tokens) {
  if (state.ready) {
    return "ERR ALREADY_INIT";
  }
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const sport = parser.parseChoice(tokens[1], parser.SPORTS);
  if (sport === null) {
    return "ERR BAD_SPORT";
  }
  const goal = parser.parseChoice(tokens[2], parser.GOALS);
  if (goal === null) {
    return "ERR BAD_GOAL";
  }
  const target = parser.inRange(tokens[3], 1, 10000);
  if (target === null) {
    return "ERR BAD_ARG";
  }
  state.ready = true;
  state.sport = sport;
  state.goal = goal;
  state.target = target;
  state.exercises = [];
  state.history = [];
  return "OK INIT " + sport + " " + goal + " target=" + target;
}

function addExercise(state, tokens) {
  if (!state.ready) {
    return "ERR NO_INIT";
  }
  if (tokens.length !== 7) {
    return "ERR SYNTAX";
  }
  const exId = parser.parseId(tokens[1]);
  if (exId === null) {
    return "ERR BAD_ID";
  }
  const kind = parser.parseChoice(tokens[2], parser.TYPES);
  if (kind === null) {
    return "ERR BAD_TYPE";
  }
  const setsCount = parser.inRange(tokens[3], 1, 20);
  const reps = parser.inRange(tokens[4], 0, 500);
  const load = parser.inRange(tokens[5], 0, 500);
  const duration = parser.inRange(tokens[6], 1, 600);
  if (setsCount === null || reps === null || load === null || duration === null) {
    return "ERR BAD_ARG";
  }
  if (store.lookup(state, exId) !== null) {
    return "ERR DUP_ID";
  }
  const record = store.createRecord(exId, kind, setsCount, reps, load, duration);
  if (!store.insert(state, record)) {
    return "ERR LIMIT";
  }
  history.record(state, "ADD", exId, null);
  return "OK ADD " + exId;
}

function updateExercise(state, tokens) {
  if (!state.ready) {
    return "ERR NO_INIT";
  }
  if (tokens.length !== 6) {
    return "ERR SYNTAX";
  }
  const exId = parser.parseId(tokens[1]);
  if (exId === null) {
    return "ERR BAD_ID";
  }
  const target = store.lookup(state, exId);
  if (target === null) {
    return "ERR NOT_FOUND";
  }
  const setsCount = parser.inRange(tokens[2], 1, 20);
  const reps = parser.inRange(tokens[3], 0, 500);
  const load = parser.inRange(tokens[4], 0, 500);
  const duration = parser.inRange(tokens[5], 1, 600);
  if (setsCount === null || reps === null || load === null || duration === null) {
    return "ERR BAD_ARG";
  }
  history.record(state, "UPDATE", exId, store.clone(target));
  target.sets = setsCount;
  target.reps = reps;
  target.load = load;
  target.duration = duration;
  return "OK UPDATE " + exId;
}

function removeExercise(state, tokens) {
  if (!state.ready) {
    return "ERR NO_INIT";
  }
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const exId = parser.parseId(tokens[1]);
  if (exId === null) {
    return "ERR BAD_ID";
  }
  const target = store.lookup(state, exId);
  if (target === null) {
    return "ERR NOT_FOUND";
  }
  history.record(state, "REMOVE", exId, store.clone(target));
  store.deleteExercise(state, exId);
  return "OK REMOVE " + exId;
}

function logSession(state, tokens) {
  if (!state.ready) {
    return "ERR NO_INIT";
  }
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const exId = parser.parseId(tokens[1]);
  if (exId === null) {
    return "ERR BAD_ID";
  }
  const target = store.lookup(state, exId);
  if (target === null) {
    return "ERR NOT_FOUND";
  }
  const actualReps = parser.inRange(tokens[2], 0, 5000);
  const rpe = parser.inRange(tokens[3], 1, 10);
  if (actualReps === null || rpe === null) {
    return "ERR BAD_ARG";
  }
  history.record(state, "LOG", exId, store.clone(target));
  target.sessions += 1;
  target.totalReps += actualReps;
  if (rpe > target.rpeMax) {
    target.rpeMax = rpe;
  }
  const score = ranking.recordScore(target);
  return "OK LOG " + exId + " sessions=" + target.sessions +
    " reps=" + target.totalReps + " score=" + score;
}

module.exports = {
  initPlanner, addExercise, updateExercise, removeExercise, logSession,
};
