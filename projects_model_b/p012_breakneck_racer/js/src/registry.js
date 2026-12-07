"use strict";

const { Fault } = require("./lexer");

const MAX_CARS = 64;
const MAX_RESULTS = 256;

function createRegistry() {
  const cars = new Map();
  const results = [];

  function get(carId) {
    const car = cars.get(carId);
    if (car === undefined) {
      throw new Fault("NOT_FOUND");
    }
    return car;
  }

  function find(carId) {
    return cars.get(carId);
  }

  function register(car) {
    if (cars.size >= MAX_CARS) {
      throw new Fault("LIMIT");
    }
    if (cars.has(car.carId)) {
      throw new Fault("DUP");
    }
    cars.set(car.carId, car);
  }

  function remove(carId) {
    cars.delete(carId);
  }

  function restore(car) {
    cars.set(car.carId, car);
  }

  function listCars() {
    return Array.from(cars.values()).sort((left, right) => {
      if (left.carId < right.carId) {
        return -1;
      }
      return left.carId > right.carId ? 1 : 0;
    });
  }

  function appendResult(result) {
    if (results.length >= MAX_RESULTS) {
      throw new Fault("LIMIT");
    }
    results.push(result);
  }

  function truncateResults(count) {
    const safe = Math.max(0, count);
    if (safe < results.length) {
      results.splice(safe, results.length - safe);
    }
  }

  function totalPoints() {
    let total = 0;
    for (const car of cars.values()) {
      total += car.points;
    }
    return total;
  }

  function totalRaces() {
    let total = 0;
    for (const car of cars.values()) {
      total += car.races;
    }
    return total;
  }

  return {
    get, find, register, remove, restore, cars: listCars,
    appendResult, truncateResults, totalPoints, totalRaces,
    size: () => cars.size,
    results: () => results.slice(),
    resultCount: () => results.length,
  };
}

module.exports = { MAX_CARS, MAX_RESULTS, createRegistry };
