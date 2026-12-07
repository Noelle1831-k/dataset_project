"use strict";

const domain = require("./domain");

function createRegistry() {
  let cars = new Map();

  function reset() {
    cars = new Map();
  }

  function add(car) {
    cars.set(car.carId, car);
  }

  function resolve(carId) {
    return cars.get(carId);
  }

  function has(carId) {
    return cars.has(carId);
  }

  function count() {
    return cars.size;
  }

  function sortedIds() {
    return Array.from(cars.keys()).sort();
  }

  function allCars() {
    return sortedIds().map((carId) => cars.get(carId));
  }

  function griddedCount() {
    let total = 0;
    for (const car of cars.values()) {
      if (car.gridded) {
        total += 1;
      }
    }
    return total;
  }

  function statusCount(status) {
    let total = 0;
    for (const car of cars.values()) {
      if (car.status === status) {
        total += 1;
      }
    }
    return total;
  }

  function finishedCount() {
    return statusCount(domain.STATUS_FINISHED);
  }

  function snapshot() {
    return sortedIds().map((carId) => domain.carToRecord(cars.get(carId)));
  }

  function restore(records) {
    cars = new Map();
    for (const record of records) {
      const car = domain.carFromRecord(Object.assign({}, record));
      cars.set(car.carId, car);
    }
  }

  return {
    reset, add, resolve, has, count, sortedIds, allCars,
    griddedCount, statusCount, finishedCount, snapshot, restore,
  };
}

module.exports = { createRegistry };
