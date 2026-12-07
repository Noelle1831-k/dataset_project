"use strict";

// State transitions for ADD, STEP and HAZARD with strict validation guards.

const { arityOk, parseId, parseInteger } = require("./parser");
const { MAX_HAZARDS, vehicleScore } = require("./store");

const SPEED_CAP = 5000;

function bounded(tok, lo, hi) {
  const val = parseInteger(tok);
  if (val === null) {
    return ["ERR ARGS", null];
  }
  if (val < lo || val > hi) {
    return ["ERR RANGE", null];
  }
  return [null, val];
}

function applyAdd(state, args) {
  if (!arityOk(args, 4)) {
    return "ERR ARGS";
  }
  const vid = parseId(args[0]);
  if (vid === null) {
    return "ERR ID";
  }
  let err = bounded(args[1], 1, 100);
  if (err[0] !== null) {
    return err[0];
  }
  const accel = err[1];
  err = bounded(args[2], 1, 100);
  if (err[0] !== null) {
    return err[0];
  }
  const handling = err[1];
  err = bounded(args[3], 1, 100);
  if (err[0] !== null) {
    return err[0];
  }
  const mass = err[1];
  const outcome = state.add(vid, accel, handling, mass);
  if (outcome !== "OK") {
    return outcome;
  }
  const veh = state.find(vid);
  return `OK ADD ${vid} ${veh.energy}`;
}

function applyHazard(state, args) {
  if (!arityOk(args, 2)) {
    return "ERR ARGS";
  }
  const sector = parseInteger(args[0]);
  if (sector === null) {
    return "ERR ARGS";
  }
  if (sector < 0 || sector > state.trackLen) {
    return "ERR SECTOR";
  }
  const level = parseInteger(args[1]);
  if (level === null) {
    return "ERR ARGS";
  }
  if (level < 1 || level > 100) {
    return "ERR RANGE";
  }
  if (state.hazards.size >= MAX_HAZARDS && !state.hazards.has(sector)) {
    return "ERR RANGE";
  }
  state.setHazard(sector, level);
  const stored = state.hazardLevel(sector);
  return `OK HAZARD ${sector} ${stored} ${state.hazards.size}`;
}

function applyStep(state, args) {
  if (!arityOk(args, 4)) {
    return "ERR ARGS";
  }
  const vid = parseId(args[0]);
  if (vid === null) {
    return "ERR ID";
  }
  const veh = state.find(vid);
  if (!veh) {
    return "ERR NOVEH";
  }
  if (veh.status === "FINISHED") {
    return "ERR FINISHED";
  }
  let err = bounded(args[1], 0, 100);
  if (err[0] !== null) {
    return err[0];
  }
  const throttle = err[1];
  err = bounded(args[2], -100, 100);
  if (err[0] !== null) {
    return err[0];
  }
  const steer = err[1];
  err = bounded(args[3], 0, 1);
  if (err[0] !== null) {
    return err[0];
  }
  const boost = err[1];

  const eff = veh.accel + Math.floor(veh.handling / 4);
  const gain = Math.floor((throttle * eff) / 100);
  const drag = Math.floor(veh.mass / 10) + Math.floor(veh.speed / 40);
  let nxt = veh.speed + gain - drag;
  if (nxt < 0) {
    nxt = 0;
  }
  const turn = Math.abs(steer);
  if (veh.handling < turn) {
    nxt -= Math.floor(turn / 25);
    if (nxt < 0) {
      nxt = 0;
    }
  }
  const cost = 1 + Math.floor(throttle / 25) + Math.floor(turn / 50);
  if (veh.energy < cost) {
    return "ERR ENERGY";
  }
  veh.energy -= cost;
  if (boost === 1 && veh.energy >= 10) {
    nxt += Math.floor(veh.handling / 2) + 5;
    veh.energy -= 10;
  }
  if (nxt > SPEED_CAP) {
    nxt = SPEED_CAP;
  }
  veh.speed = nxt;
  veh.pos += 1 + Math.floor(nxt / 100);
  state.tick += 1;
  state.totalSteps += 1;
  if (veh.pos >= state.trackLen) {
    veh.pos = state.trackLen;
    if (veh.status !== "FINISHED") {
      veh.status = "FINISHED";
      veh.finishTick = state.tick;
    }
  } else {
    veh.status = "RUNNING";
  }
  const level = state.hazardLevel(veh.pos);
  if (level > 0) {
    veh.energy -= level;
    if (veh.energy < 0) {
      veh.energy = 0;
    }
    veh.speed = Math.floor((veh.speed * (100 - level)) / 100);
    veh.spins += 1;
  }
  return `OK STEP ${vid} ${veh.pos} ${veh.speed} ${veh.energy} ${veh.status}`;
}

function applyScore(state, args) {
  if (!arityOk(args, 1)) {
    return "ERR ARGS";
  }
  const vid = parseId(args[0]);
  if (vid === null) {
    return "ERR ID";
  }
  const veh = state.find(vid);
  if (!veh) {
    return "ERR NOVEH";
  }
  return `SCORE ${vid} ${vehicleScore(veh, state.trackLen)}`;
}

module.exports = {
  SPEED_CAP,
  applyAdd,
  applyHazard,
  applyStep,
  applyScore,
};
