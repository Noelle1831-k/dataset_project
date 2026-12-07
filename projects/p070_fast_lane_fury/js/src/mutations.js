"use strict";

const store = require("./store");

const FIELD_BOUNDS = {
  speed: [50, 400],
  grip: [10, 100],
  reliability: [1, 100]
};

function addCar(state, cid, name, speed, grip, rel) {
  if (state.cars.length >= store.MAX_CARS) {
    return "FULL";
  }
  if (store.findCar(state, cid) !== null) {
    return "DUP_ID";
  }
  state.cars.push({ id: cid, name: name, speed: speed,
    grip: grip, reliability: rel });
  return null;
}

function updateCar(state, cid, field, value) {
  const car = store.findCar(state, cid);
  if (car === null) {
    return "NOT_FOUND";
  }
  const bounds = FIELD_BOUNDS[field];
  if (bounds === undefined) {
    return "BAD_FIELD";
  }
  if (value < bounds[0] || value > bounds[1]) {
    return "RANGE";
  }
  car[field] = value;
  return null;
}

function deleteCar(state, cid) {
  const idx = store.carIndex(state, cid);
  if (idx < 0) {
    return "NOT_FOUND";
  }
  state.cars.splice(idx, 1);
  return null;
}

function raceTime(track, car) {
  const prof = store.trackProfile(track);
  const straight = Math.floor((prof.lengthM * 3600) / car.speed);
  const turn = Math.floor((prof.turns * 12000) / car.grip);
  const lap = Math.floor(((straight + turn) * prof.surfaceBp) / 1000);
  const risk = (store.foldCode(track) * 7 + store.foldCode(car.id)) % 100;
  let penalty = 0;
  if (risk >= car.reliability) {
    penalty = 1500 + (risk % 7) * 250;
  }
  return lap * prof.laps + penalty;
}

function recordRace(state, track, car) {
  if (state.results.length >= store.MAX_RESULTS) {
    return null;
  }
  const total = raceTime(track, car);
  state.seq += 1;
  state.results.push({ track: track, car: car.id, ms: total, seq: state.seq });
  return total;
}

module.exports = { FIELD_BOUNDS, addCar, updateCar, deleteCar, raceTime, recordRace };
