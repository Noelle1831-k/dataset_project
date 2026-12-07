"use strict";

function listCars(state, minSpeed) {
  const picked = [];
  for (let i = 0; i < state.cars.length; i += 1) {
    const car = state.cars[i];
    if (car.speed < minSpeed) {
      continue;
    }
    picked.push(car);
  }
  picked.sort((left, right) => (left.id < right.id ? -1 : left.id > right.id ? 1 : 0));
  return picked;
}

function carsOnTrack(state, track) {
  const seen = [];
  for (let i = 0; i < state.results.length; i += 1) {
    const res = state.results[i];
    if (res.track !== track) {
      continue;
    }
    if (seen.indexOf(res.car) >= 0) {
      continue;
    }
    seen.push(res.car);
  }
  return seen;
}

function fastestFor(state, track, cid) {
  let best = null;
  for (let i = 0; i < state.results.length; i += 1) {
    const res = state.results[i];
    if (res.track !== track || res.car !== cid) {
      continue;
    }
    if (best === null || res.ms < best.ms) {
      best = res;
    }
  }
  return best;
}

module.exports = { listCars, carsOnTrack, fastestFor };
