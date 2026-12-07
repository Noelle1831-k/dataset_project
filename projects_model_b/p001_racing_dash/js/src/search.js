"use strict";

const domain = require("./domain");

function lapsOf(car) {
  return Math.floor(car.dist / domain.TRACK_LEN);
}

function compareTotal(left, right) {
  const leftFinished = left.status === domain.STATUS_FINISHED ? 0 : 1;
  const rightFinished = right.status === domain.STATUS_FINISHED ? 0 : 1;
  if (leftFinished !== rightFinished) return leftFinished - rightFinished;
  if (leftFinished === 0) {
    if (left.finishTick !== right.finishTick) return left.finishTick - right.finishTick;
    if (left.finishSeq !== right.finishSeq) return left.finishSeq - right.finishSeq;
  }
  if (left.dist !== right.dist) return right.dist - left.dist;
  return left.carId < right.carId ? -1 : left.carId > right.carId ? 1 : 0;
}

function sortCars(cars, mode) {
  const ranked = cars.slice();
  if (mode === "energy") {
    ranked.sort((a, b) => b.energy - a.energy || b.dist - a.dist ||
      (a.carId < b.carId ? -1 : a.carId > b.carId ? 1 : 0));
  } else if (mode === "laps") {
    ranked.sort((a, b) => lapsOf(b) - lapsOf(a) || b.dist - a.dist ||
      (a.carId < b.carId ? -1 : a.carId > b.carId ? 1 : 0));
  } else if (mode === "name") {
    ranked.sort((a, b) => (a.name < b.name ? -1 : a.name > b.name ? 1 : 0) ||
      (a.carId < b.carId ? -1 : a.carId > b.carId ? 1 : 0));
  } else {
    ranked.sort(compareTotal);
  }
  return ranked;
}

function filterCars(cars, statusFilter, minEnergy) {
  return cars.filter((car) => {
    if (statusFilter !== null && car.status !== statusFilter) return false;
    return car.energy >= minEnergy;
  });
}

function buildLeaderboard(cars, statusFilter, minEnergy, sortMode, topK) {
  const filtered = filterCars(cars, statusFilter, minEnergy);
  return sortCars(filtered, sortMode).slice(0, topK);
}

function statusChoices() {
  return new Set([domain.STATUS_ACTIVE, domain.STATUS_FINISHED, domain.STATUS_RETIRED]);
}

module.exports = { lapsOf, sortCars, filterCars, buildLeaderboard, statusChoices };
