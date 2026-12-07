// Indexed repositories for registered cars and live races.
'use strict';

function createRegistry() {
  const cars = new Map();
  const races = new Map();

  function addCar(car) {
    if (cars.has(car.id)) return false;
    cars.set(car.id, car);
    return true;
  }

  function getCar(carId) {
    return cars.get(carId) || null;
  }

  function hasCar(carId) {
    return cars.has(carId);
  }

  function addRace(race) {
    if (races.has(race.id)) return false;
    races.set(race.id, race);
    return true;
  }

  function getRace(raceId) {
    return races.get(raceId) || null;
  }

  function carCount() {
    return cars.size;
  }

  function raceCount() {
    return races.size;
  }

  function allCars() {
    return Array.from(cars.values());
  }

  function entrant(race, carId) {
    if (race === null || race === undefined) return null;
    return race.entrants.get(carId) || null;
  }

  function counters() {
    return { cars: cars.size, races: races.size };
  }

  return {
    addCar, getCar, hasCar, addRace, getRace,
    carCount, raceCount, allCars, entrant, counters,
  };
}

module.exports = { createRegistry };
