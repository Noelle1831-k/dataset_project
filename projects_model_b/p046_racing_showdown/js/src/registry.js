"use strict";

const { MAX_CARS, ACTIVE } = require("./domain");

function createRegistry(state) {
  function find(cid) {
    for (const car of state.cars) {
      if (car.cid === cid) {
        return car;
      }
    }
    return undefined;
  }

  function has(cid) {
    return find(cid) !== undefined;
  }

  function add(car) {
    if (has(car.cid)) {
      return "DUPLICATE";
    }
    if (state.cars.length >= MAX_CARS) {
      return "RANGE";
    }
    state.cars.push(car);
    return null;
  }

  function count() {
    return state.cars.length;
  }

  function activeCount() {
    let total = 0;
    for (const car of state.cars) {
      if (car.status === ACTIVE) {
        total += 1;
      }
    }
    return total;
  }

  function finishedCount() {
    return state.finishOrder.length;
  }

  function totalScore() {
    let total = 0;
    for (const car of state.cars) {
      total += car.score;
    }
    return total;
  }

  function teamCount(team) {
    return state.cars.filter((car) => car.team === team).length;
  }

  return { find, has, add, count, activeCount, finishedCount, totalScore, teamCount };
}

module.exports = { createRegistry };
