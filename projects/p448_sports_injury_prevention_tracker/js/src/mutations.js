"use strict";

// State transitions for creations, recovery updates and plan refreshes.
const parser = require("./parser");
const store = require("./store");
const ranking = require("./ranking");

function createAthlete(state, hist, tokens) {
  if (!parser.arity(tokens, 6)) {
    return "ERR ARG";
  }
  const aid = tokens[1];
  const name = tokens[2];
  const sport = tokens[3];
  if (!parser.isName(aid) || !parser.isName(name) || !parser.isName(sport)) {
    return "ERR ARG";
  }
  const age = parser.parseInteger(tokens[4], 10, 90);
  const level = parser.parseInteger(tokens[5], 1, 5);
  if (age === null || level === null) {
    return "ERR ARG";
  }
  if (state.getAthlete(aid) !== undefined) {
    return "ERR DUP";
  }
  const athlete = new store.Athlete(aid, name, sport, age, level);
  state.addAthlete(athlete);
  hist.push({ kind: "ATHLETE", aid });
  return "OK ATHLETE " + aid;
}

function createExercise(state, hist, tokens) {
  if (!parser.arity(tokens, 6)) {
    return "ERR ARG";
  }
  const eid = tokens[1];
  const name = tokens[2];
  const sport = tokens[3];
  if (!parser.isName(eid) || !parser.isName(name) || !parser.isName(sport)) {
    return "ERR ARG";
  }
  const secs = parser.parseInteger(tokens[4], 30, 600);
  const load = parser.parseInteger(tokens[5], 1, 10);
  if (secs === null || load === null) {
    return "ERR ARG";
  }
  if (state.getExercise(eid) !== undefined) {
    return "ERR DUP";
  }
  if (state.exerciseCount() >= store.MAX_EXERCISES) {
    return "ERR LIMIT";
  }
  const exercise = new store.Exercise(eid, name, sport, secs, load);
  state.addExercise(exercise);
  hist.push({ kind: "EXERCISE", eid });
  return "OK EXERCISE " + eid;
}

function logInjury(state, hist, tokens) {
  if (!parser.arity(tokens, 6)) {
    return "ERR ARG";
  }
  const iid = tokens[1];
  const aid = tokens[2];
  const kind = tokens[3];
  if (!parser.isName(iid) || !parser.isName(aid) || !parser.isName(kind)) {
    return "ERR ARG";
  }
  const severity = parser.parseInteger(tokens[4], 1, 10);
  const days = parser.parseInteger(tokens[5], 0, 3650);
  if (severity === null || days === null) {
    return "ERR ARG";
  }
  if (state.getInjury(iid) !== undefined) {
    return "ERR DUP";
  }
  if (state.getAthlete(aid) === undefined) {
    return "ERR NOENT";
  }
  const injury = new store.Injury(iid, aid, kind, severity, days);
  state.addInjury(injury);
  hist.push({ kind: "INJURY", iid });
  return "OK INJURY " + iid;
}

function updateProgress(state, hist, tokens) {
  if (!parser.arity(tokens, 3)) {
    return "ERR ARG";
  }
  const iid = tokens[1];
  const delta = parser.parseInteger(tokens[2], -100, 100);
  if (!parser.isName(iid) || delta === null) {
    return "ERR ARG";
  }
  const record = state.getInjury(iid);
  if (record === undefined) {
    return "ERR NOENT";
  }
  const updated = record.recovery + delta;
  if (updated < 0 || updated > 100) {
    return "ERR RANGE";
  }
  hist.push({ kind: "PROGRESS", iid, recovery: record.recovery });
  record.recovery = updated;
  return "OK PROGRESS " + iid + " " + updated;
}

function planRoutine(state, hist, tokens) {
  if (!parser.arity(tokens, 3)) {
    return "ERR ARG";
  }
  const aid = tokens[1];
  const budget = parser.parseInteger(tokens[2], 60, 1800);
  if (!parser.isName(aid) || budget === null) {
    return "ERR ARG";
  }
  const athlete = state.getAthlete(aid);
  if (athlete === undefined) {
    return "ERR NOENT";
  }
  hist.push({ kind: "ROUTINE", aid, planSecs: athlete.planSecs, planValue: athlete.planValue });
  const plan = ranking.selectPlan(state, athlete, budget);
  athlete.planSecs = plan.secs;
  athlete.planValue = plan.value;
  return "ROUTINE " + aid + " " + plan.ids.length + " " + plan.secs + " " +
    plan.value + " " + parser.joinIds(plan.ids);
}

module.exports = { createAthlete, createExercise, logInjury, updateProgress, planRoutine };
