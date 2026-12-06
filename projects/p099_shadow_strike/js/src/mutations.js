"use strict";

const store = require("./store");
const history = require("./history");
const { CommandError, validName, parseInteger } = require("./parser");

const MAX_TARGETS = 700;

function addTarget(state, past, tid, zone, difficulty, value) {
  if (!validName(zone)) {
    throw new CommandError("BAD_ID");
  }
  if (state.targets.has(tid)) {
    throw new CommandError("DUP_ID");
  }
  if (state.targets.size >= MAX_TARGETS) {
    throw new CommandError("FULL");
  }
  history.push(past, state);
  store.addTarget(state, tid, zone, difficulty, value);
  state.turn += 1;
  return "OK ADD " + tid;
}

function updateTarget(state, past, tid, field, rawValue) {
  const target = store.findTarget(state, tid);
  if (target === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  const name = field.toLowerCase();
  let newZone = target.zone;
  let newDifficulty = target.difficulty;
  let newValue = target.value;
  if (name === "zone") {
    if (!validName(rawValue)) {
      throw new CommandError("BAD_ID");
    }
    newZone = rawValue;
  } else if (name === "difficulty") {
    newDifficulty = bounded(rawValue, 1, 100);
  } else if (name === "value") {
    newValue = bounded(rawValue, 0, 10000);
  } else {
    throw new CommandError("BAD_FIELD");
  }
  history.push(past, state);
  target.zone = newZone;
  target.difficulty = newDifficulty;
  target.value = newValue;
  state.turn += 1;
  return "OK UPDATE " + tid + " " + name;
}

function removeTarget(state, past, tid) {
  if (store.findTarget(state, tid) === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  history.push(past, state);
  store.removeTarget(state, tid);
  state.turn += 1;
  return "OK REMOVE " + tid;
}

function strikeTarget(state, past, tid, power, stealth) {
  const target = store.findTarget(state, tid);
  if (target === undefined) {
    throw new CommandError("NOT_FOUND");
  }
  if (target.status !== 0) {
    throw new CommandError("TARGET_DOWN");
  }
  history.push(past, state);
  const effort = power * 3 + stealth * 2 + (100 - target.difficulty);
  target.attempts += 1;
  state.turn += 1;
  if (effort >= 240) {
    const gained = target.value * 2 + stealth * 5;
    state.score += gained;
    state.alert = Math.max(0, state.alert - stealth * 2);
    state.combo += 1;
    target.status = 1;
    return "OK STRIKE " + tid + " HIT " + gained + " " + state.score + " " + state.alert;
  }
  const penalty = Math.floor(power / 2);
  state.score -= penalty;
  state.alert = Math.min(1000, state.alert + Math.floor(target.difficulty / 2) + 10);
  state.combo = 0;
  return "OK STRIKE " + tid + " MISS " + state.score + " " + state.alert;
}

function bounded(rawValue, low, high) {
  const value = parseInteger(rawValue);
  if (value < low || value > high) {
    throw new CommandError("RANGE");
  }
  return value;
}

module.exports = { MAX_TARGETS, addTarget, updateTarget, removeTarget, strikeTarget };
