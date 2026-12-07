"use strict";

const MAX_CARS = 200;
const MAX_RESULTS = 5000;
const HASH_MOD = 1000003;

function foldCode(text) {
  let acc = 0;
  for (let i = 0; i < text.length; i += 1) {
    acc = (acc * 31 + text.charCodeAt(i)) % HASH_MOD;
  }
  return acc;
}

function newState() {
  return { cars: [], results: [], seq: 0 };
}

function findCar(state, cid) {
  for (let i = 0; i < state.cars.length; i += 1) {
    if (state.cars[i].id === cid) {
      return state.cars[i];
    }
  }
  return null;
}

function carIndex(state, cid) {
  let idx = 0;
  while (idx < state.cars.length) {
    if (state.cars[idx].id === cid) {
      return idx;
    }
    idx += 1;
  }
  return -1;
}

function cloneState(state) {
  const cars = [];
  for (let i = 0; i < state.cars.length; i += 1) {
    const car = state.cars[i];
    cars.push({ id: car.id, name: car.name, speed: car.speed,
      grip: car.grip, reliability: car.reliability });
  }
  const results = [];
  for (let i = 0; i < state.results.length; i += 1) {
    const res = state.results[i];
    results.push({ track: res.track, car: res.car, ms: res.ms, seq: res.seq });
  }
  return { cars, results, seq: state.seq };
}

function trackProfile(code) {
  const h = foldCode(code);
  const laps = 2 + (h % 3);
  const lengthM = 2000 + ((Math.floor(h / 3)) % 6) * 500;
  const turns = 4 + ((Math.floor(h / 7)) % 5);
  const surfaceBp = 900 + ((Math.floor(h / 11)) % 101);
  return { laps, lengthM, turns, surfaceBp };
}

module.exports = {
  MAX_CARS,
  MAX_RESULTS,
  HASH_MOD,
  foldCode,
  newState,
  findCar,
  carIndex,
  cloneState,
  trackProfile
};
