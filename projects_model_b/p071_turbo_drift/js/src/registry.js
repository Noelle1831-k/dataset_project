"use strict";
const { cloneCar } = require("./domain");
function createRegistry() {
  const cars = new Map();
  let runs = 0;
  function add(car) {
    if (cars.size >= 256) return null;
    cars.set(car.carId, car);
    return car;
  }
  function get(carId) { return cars.get(carId) || null; }
  function has(carId) { return cars.has(carId); }
  function count() { return cars.size; }
  function noteRun() { runs += 1; return runs; }
  function runCount() { return runs; }
  function allCars() { return Array.from(cars.keys()).sort().map((key) => cars.get(key)); }
  function snapshot() {
    const copy = new Map();
    for (const [key, car] of cars.entries()) copy.set(key, cloneCar(car));
    return copy;
  }
  function restore(snapshotMap) {
    cars.clear();
    runs = 0;
    for (const [key, car] of snapshotMap.entries()) {
      cars.set(key, cloneCar(car));
      runs += car.runs;
    }
  }
  return { add, get, has, count, noteRun, runCount, allCars, snapshot, restore };
}
module.exports = { createRegistry };
