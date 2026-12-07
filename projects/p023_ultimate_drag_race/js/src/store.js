"use strict";

const MAX_CARS = 64;
const MAX_HISTORY = 64;

function newCar(cid, accel, topSpeed, nitro) {
  return {
    id: cid,
    accel: accel,
    topSpeed: topSpeed,
    nitro: nitro,
    best: 0,
    wins: 0,
    races: 0,
  };
}

function newRace(ia, ib, cidA, cidB) {
  return {
    ia: ia,
    ib: ib,
    a: cidA,
    b: cidB,
    posA: 0,
    posB: 0,
    spdA: 0,
    spdB: 0,
    boostA: 0,
    boostB: 0,
    ticks: 0,
    active: true,
    winner: "",
    time: 0,
  };
}

function newState() {
  return {
    trackLen: 0,
    cars: [],
    race: null,
    racesDone: 0,
    history: [],
  };
}

function findCar(state, cid) {
  const cars = state.cars;
  for (let i = 0; i < cars.length; i += 1) {
    if (cars[i].id === cid) {
      return i;
    }
  }
  return -1;
}

function getCar(state, cid) {
  const index = findCar(state, cid);
  if (index < 0) {
    return null;
  }
  return state.cars[index];
}

function cloneCar(car) {
  return {
    id: car.id,
    accel: car.accel,
    topSpeed: car.topSpeed,
    nitro: car.nitro,
    best: car.best,
    wins: car.wins,
    races: car.races,
  };
}

function cloneState(state) {
  const cars = [];
  for (let i = 0; i < state.cars.length; i += 1) {
    cars.push(cloneCar(state.cars[i]));
  }
  const race = state.race === null ? null : Object.assign({}, state.race);
  return {
    trackLen: state.trackLen,
    cars: cars,
    race: race,
    racesDone: state.racesDone,
  };
}

function restoreState(target, snap) {
  const cars = [];
  for (let i = 0; i < snap.cars.length; i += 1) {
    cars.push(cloneCar(snap.cars[i]));
  }
  target.trackLen = snap.trackLen;
  target.cars = cars;
  target.race = snap.race === null ? null : Object.assign({}, snap.race);
  target.racesDone = snap.racesDone;
  return target;
}

module.exports = {
  MAX_CARS,
  MAX_HISTORY,
  newCar,
  newRace,
  newState,
  findCar,
  getCar,
  cloneCar,
  cloneState,
  restoreState,
};
