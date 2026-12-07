"use strict";

// State transitions for cars, tuning, races and weather, with undo push points.

const analytics = require("./analytics");
const parser = require("./parser");
const store = require("./store");

function addCar(state, hist, args) {
  if (args.length !== 5) {
    return "ERR ARGS";
  }
  const cid = args[0];
  if (!parser.validId(cid)) {
    return "ERR DOMAIN";
  }
  const hp = parser.parseBounded(args[1], 0, 1200);
  const mass = parser.parseBounded(args[2], 100, 3000);
  const grip = parser.parseBounded(args[3], 0, 10000);
  const mode = parser.modeIndex(args[4]);
  if (hp === null || mass === null || grip === null || mode < 0) {
    return "ERR DOMAIN";
  }
  if (state.cars[cid] !== undefined) {
    return "ERR DUP_CAR";
  }
  if (Object.keys(state.cars).length >= store.MAX_CARS) {
    return "ERR DOMAIN";
  }
  hist.push(state);
  state.cars[cid] = new store.Car(cid, hp, mass, grip, mode);
  return "OK " + cid;
}

function tune(state, hist, args) {
  if (args.length !== 2) {
    return "ERR ARGS";
  }
  const car = store.getCar(state, args[0]);
  if (car === null) {
    return "ERR NO_CAR";
  }
  const amount = parser.parseBounded(args[1], 1, 50);
  if (amount === null) {
    return "ERR DOMAIN";
  }
  hist.push(state);
  const tuned = Math.min(car.tuned + amount, 100);
  car.tuned = tuned;
  return "OK " + car.cid + " " + tuned;
}

function race(state, hist, args) {
  if (args.length !== 5) {
    return "ERR ARGS";
  }
  const rid = parser.parseBounded(args[0], 1, 1000000000);
  if (rid === null) {
    return "ERR DOMAIN";
  }
  if (rid <= store.maxRid(state)) {
    return "ERR DUP_RACE";
  }
  const car = store.getCar(state, args[1]);
  if (car === null) {
    return "ERR NO_CAR";
  }
  const track = parser.trackIndex(args[2]);
  if (track < 0) {
    return "ERR BAD_TRACK";
  }
  const ticks = parser.parseBounded(args[3], 1, 600);
  const laps = parser.parseBounded(args[4], 1, 9);
  if (ticks === null || laps === null) {
    return "ERR DOMAIN";
  }
  if (state.races.length >= store.MAX_RACES) {
    return "ERR DOMAIN";
  }
  const weather = analytics.weatherFor(state, track);
  const total = analytics.simulate(car.hp, car.mass, car.grip, car.mode, car.tuned,
    track, ticks, laps, weather);
  hist.push(state);
  state.races.push(new store.Race(rid, car.cid, track, ticks, laps, total));
  return "OK " + rid + " " + total;
}

function weather(state, hist, args) {
  if (args.length === 1) {
    const code = parser.weatherIndex(args[0]);
    if (code < 0) {
      return "ERR DOMAIN";
    }
    hist.push(state);
    state.weather = code;
    return "OK " + parser.WEATHERS[code];
  }
  if (args.length === 2) {
    const track = parser.trackIndex(args[0]);
    if (track < 0) {
      return "ERR BAD_TRACK";
    }
    const code = parser.weatherIndex(args[1]);
    if (code < 0) {
      return "ERR DOMAIN";
    }
    hist.push(state);
    state.overrides[track] = code;
    return "OK " + parser.WEATHERS[code];
  }
  return "ERR ARGS";
}

module.exports = { addCar, tune, race, weather };
