"use strict";

const { Fault, intIn, requireKeys } = require("./lexer");

const FILTER_KEYS = ["min_points", "min_races", "status"];

function filterCars(repository, args) {
  requireKeys(args, [], FILTER_KEYS);
  const minPoints = Object.hasOwn(args, "min_points") ? intIn(args.min_points, 0, 100000) : 0;
  const minRaces = Object.hasOwn(args, "min_races") ? intIn(args.min_races, 0, 100000) : 0;
  const status = Object.hasOwn(args, "status") ? args.status : "all";
  if (status !== "all" && status !== "ready" && status !== "retired") {
    throw new Fault("ARG");
  }
  const selected = repository.cars().filter((car) => {
    if (car.points < minPoints || car.races < minRaces) {
      return false;
    }
    if (status === "ready" && car.damage >= 100) {
      return false;
    }
    if (status === "retired" && car.damage < 100) {
      return false;
    }
    return true;
  });
  const lines = ["OK FILTER count=" + selected.length];
  for (const car of selected) {
    lines.push("CAR car=" + car.carId + " points=" + car.points + " best=" + car.best
      + " races=" + car.races + " damage=" + car.damage + " tune=" + car.tune);
  }
  return lines;
}

function compareId(left, right) {
  if (left.carId < right.carId) {
    return -1;
  }
  return left.carId > right.carId ? 1 : 0;
}

function orderCars(cars, sortKey) {
  const ordered = cars.slice();
  ordered.sort((left, right) => {
    let primary = left.points - right.points;
    if (sortKey === "best") {
      primary = left.best - right.best;
    } else if (sortKey === "races") {
      primary = left.races - right.races;
    }
    if (primary !== 0) {
      return -primary;
    }
    return compareId(left, right);
  });
  return ordered;
}

function leaderboard(repository, topK, sortKey) {
  const cars = orderCars(repository.cars(), sortKey);
  if (cars.length === 0) {
    throw new Fault("EMPTY");
  }
  const shown = Math.min(topK, cars.length);
  const lines = ["OK LEADERBOARD count=" + shown];
  for (let index = 0; index < shown; index += 1) {
    const car = cars[index];
    lines.push("RANK pos=" + (index + 1) + " car=" + car.carId + " points=" + car.points
      + " best=" + car.best + " races=" + car.races);
  }
  return lines;
}

module.exports = { filterCars, orderCars, leaderboard };
