"use strict";

const SORTS = ["score", "dist", "energy"];

function compareIds(left, right) {
  if (left.cid < right.cid) {
    return -1;
  }
  if (left.cid > right.cid) {
    return 1;
  }
  return 0;
}

function compareCars(left, right, mode) {
  if (mode === "dist") {
    if (left.dist !== right.dist) {
      return right.dist - left.dist;
    }
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return compareIds(left, right);
  }
  if (mode === "energy") {
    if (left.energy !== right.energy) {
      return right.energy - left.energy;
    }
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    return compareIds(left, right);
  }
  if (left.score !== right.score) {
    return right.score - left.score;
  }
  if (left.dist !== right.dist) {
    return right.dist - left.dist;
  }
  return compareIds(left, right);
}

function selectCars(state, team = null, minScore = 0) {
  const picked = [];
  for (const car of state.cars) {
    if (team !== null && car.team !== team) {
      continue;
    }
    if (car.score < minScore) {
      continue;
    }
    picked.push(car);
  }
  return picked;
}

function rankCars(state, team = null, minScore = 0, sortMode = "score", top = 128) {
  const picked = selectCars(state, team, minScore);
  picked.sort((left, right) => compareCars(left, right, sortMode));
  return picked.slice(0, top);
}

function distanceSpan(cars) {
  if (cars.length === 0) {
    return 0;
  }
  let low = cars[0].dist;
  let high = cars[0].dist;
  for (const car of cars) {
    if (car.dist < low) {
      low = car.dist;
    }
    if (car.dist > high) {
      high = car.dist;
    }
  }
  return high - low;
}

function statusBuckets(cars) {
  let active = 0;
  let finished = 0;
  for (const car of cars) {
    if (car.status === "ACTIVE") {
      active += 1;
    } else {
      finished += 1;
    }
  }
  return { active, finished };
}

module.exports = { SORTS, selectCars, rankCars, compareCars, distanceSpan, statusBuckets };
