"use strict";
// World container, car factory and lookup helpers.

const MAX_CARS = 32;
const MAX_HISTORY = 200;

function makeCar(cid, name, grip, power) {
  return {
    id: cid,
    name: name,
    grip: grip,
    power: power,
    score: 0,
    combo: 0,
    state: "READY",
    drifts: 0,
    spins: 0,
  };
}

function makeWorld() {
  return {
    init: false,
    tick: 0,
    cars: [],
    history: [],
    seedGrip: 50,
    seedPower: 50,
  };
}

function resetWorld(world, grip, power) {
  world.init = true;
  world.tick = 0;
  world.cars = [];
  world.history = [];
  world.seedGrip = grip;
  world.seedPower = power;
}

function findCar(world, cid) {
  for (let idx = 0; idx < world.cars.length; idx += 1) {
    if (world.cars[idx].id === cid) {
      return idx;
    }
  }
  return -1;
}

function carCount(world) {
  return world.cars.length;
}

function isFull(world) {
  return world.cars.length >= MAX_CARS;
}

function cloneCars(cars) {
  const out = [];
  for (let i = 0; i < cars.length; i += 1) {
    const car = cars[i];
    out.push({
      id: car.id,
      name: car.name,
      grip: car.grip,
      power: car.power,
      score: car.score,
      combo: car.combo,
      state: car.state,
      drifts: car.drifts,
      spins: car.spins,
    });
  }
  return out;
}

module.exports = { MAX_CARS, MAX_HISTORY, makeCar, makeWorld, resetWorld, findCar, carCount, isFull, cloneCars };
