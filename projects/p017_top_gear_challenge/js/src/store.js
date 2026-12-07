const MAX_CARS = 64;

class Car {
  constructor(cid, speed, eff, fuel) {
    this.cid = cid;
    this.speed = speed;
    this.eff = eff;
    this.pos = 0;
    this.fuel = fuel;
    this.elapsed = 0;
    this.points = 0;
    this.finished = 0;
  }
}

class State {
  constructor() {
    this.initialized = false;
    this.trackLen = 0;
    this.timeLimit = 0;
    this.fuelCap = 0;
    this.cars = [];
    this.retired = 0;
    this.history = [];
  }
}

function freshState() {
  return new State();
}

function resetState(state, trackLen, timeLimit, fuelCap) {
  state.initialized = true;
  state.trackLen = trackLen;
  state.timeLimit = timeLimit;
  state.fuelCap = fuelCap;
  state.cars = [];
  state.retired = 0;
  state.history = [];
}

function findIndex(state, cid) {
  for (let index = 0; index < state.cars.length; index += 1) {
    if (state.cars[index].cid === cid) {
      return index;
    }
  }
  return -1;
}

function findCar(state, cid) {
  const index = findIndex(state, cid);
  if (index < 0) {
    return null;
  }
  return state.cars[index];
}

function addCar(state, cid, speed, eff) {
  if (state.cars.length >= MAX_CARS) {
    return false;
  }
  state.cars.push(new Car(cid, speed, eff, state.fuelCap));
  return true;
}

function removeCar(state, index) {
  state.cars.splice(index, 1);
}

module.exports = { MAX_CARS, Car, State, freshState, resetState, findIndex, findCar, addCar, removeCar };
