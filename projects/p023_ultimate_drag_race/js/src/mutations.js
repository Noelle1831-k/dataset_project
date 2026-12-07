"use strict";

const parser = require("./parser");
const store = require("./store");

const BOOST_TICKS = 3;
const MAX_NITRO = 5;

function doInit(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const trackLen = parser.parseRange(args[0], 10, 100000);
  if (trackLen === null) {
    return ["ERR ARG"];
  }
  state.trackLen = trackLen;
  state.cars = [];
  state.race = null;
  state.racesDone = 0;
  return ["OK INIT " + trackLen];
}

function doCar(state, args) {
  if (args.length !== 4) {
    return ["ERR SYNTAX"];
  }
  const cid = args[0];
  if (!parser.isValidId(cid)) {
    return ["ERR ARG"];
  }
  const accel = parser.parseRange(args[1], 1, 300);
  const topSpeed = parser.parseRange(args[2], 1, 2000);
  const nitro = parser.parseRange(args[3], 0, MAX_NITRO);
  if (accel === null || topSpeed === null || nitro === null) {
    return ["ERR ARG"];
  }
  if (state.trackLen <= 0) {
    return ["ERR NO_INIT"];
  }
  if (accel > topSpeed) {
    return ["ERR DOMAIN"];
  }
  if (store.findCar(state, cid) >= 0) {
    return ["ERR DUP_CAR"];
  }
  if (state.cars.length >= store.MAX_CARS) {
    return ["ERR FULL"];
  }
  state.cars.push(store.newCar(cid, accel, topSpeed, nitro));
  return ["OK CAR " + cid + " " + accel + " " + topSpeed + " " + nitro];
}

function doRace(state, args) {
  if (args.length !== 2) {
    return ["ERR SYNTAX"];
  }
  const cidA = args[0];
  const cidB = args[1];
  if (!parser.isValidId(cidA) || !parser.isValidId(cidB)) {
    return ["ERR ARG"];
  }
  if (state.trackLen <= 0) {
    return ["ERR NO_INIT"];
  }
  if (cidA === cidB) {
    return ["ERR DOMAIN"];
  }
  const race = state.race;
  if (race !== null && race.active) {
    return ["ERR RACE_ACTIVE"];
  }
  const ia = store.findCar(state, cidA);
  const ib = store.findCar(state, cidB);
  if (ia < 0 || ib < 0) {
    return ["ERR NO_CAR"];
  }
  state.race = store.newRace(ia, ib, cidA, cidB);
  return ["OK RACE " + cidA + " " + cidB];
}

function doNitro(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const cid = args[0];
  if (!parser.isValidId(cid)) {
    return ["ERR ARG"];
  }
  const race = state.race;
  if (race === null || !race.active) {
    return ["ERR NO_RACE"];
  }
  const index = store.findCar(state, cid);
  if (index < 0) {
    return ["ERR NO_CAR"];
  }
  if (index !== race.ia && index !== race.ib) {
    return ["ERR NOT_RACING"];
  }
  const car = state.cars[index];
  if (car.nitro <= 0) {
    return ["ERR NO_NITRO"];
  }
  const isLaneA = index === race.ia;
  if (isLaneA && race.boostA > 0) {
    return ["ERR NITRO_ACTIVE"];
  }
  if (!isLaneA && race.boostB > 0) {
    return ["ERR NITRO_ACTIVE"];
  }
  if (isLaneA) {
    race.boostA = BOOST_TICKS;
  } else {
    race.boostB = BOOST_TICKS;
  }
  car.nitro -= 1;
  return ["OK NITRO " + cid + " " + car.nitro];
}

function applyTick(cars, race) {
  const carA = cars[race.ia];
  let accelA = carA.accel;
  if (race.boostA > 0) {
    accelA = accelA * 2;
    race.boostA -= 1;
  }
  let speedA = race.spdA + accelA;
  if (speedA > carA.topSpeed) {
    speedA = carA.topSpeed;
  }
  race.spdA = speedA;
  race.posA += speedA;
  const carB = cars[race.ib];
  let accelB = carB.accel;
  if (race.boostB > 0) {
    accelB = accelB * 2;
    race.boostB -= 1;
  }
  let speedB = race.spdB + accelB;
  if (speedB > carB.topSpeed) {
    speedB = carB.topSpeed;
  }
  race.spdB = speedB;
  race.posB += speedB;
  race.ticks += 1;
}

function resolveFinish(state, race) {
  const trackLen = state.trackLen;
  const cars = state.cars;
  const crossedA = race.posA >= trackLen;
  const crossedB = race.posB >= trackLen;
  if (!crossedA && !crossedB) {
    return null;
  }
  let winnerLane = 0;
  if (crossedA && crossedB) {
    if (race.posB > race.posA) {
      winnerLane = 1;
    } else if (race.posA === race.posB && race.b < race.a) {
      winnerLane = 1;
    }
  } else if (crossedB) {
    winnerLane = 1;
  }
  race.active = false;
  race.time = race.ticks;
  const winner = winnerLane === 0 ? race.a : race.b;
  race.winner = winner;
  cars[race.ia].races += 1;
  cars[race.ib].races += 1;
  const winnerCar = winnerLane === 0 ? cars[race.ia] : cars[race.ib];
  winnerCar.wins += 1;
  if (winnerCar.best === 0 || race.time < winnerCar.best) {
    winnerCar.best = race.time;
  }
  if (winnerCar.nitro < MAX_NITRO) {
    winnerCar.nitro += 1;
  }
  state.racesDone += 1;
  return winner;
}

function doStep(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const ticks = parser.parseRange(args[0], 1, 5000);
  if (ticks === null) {
    return ["ERR ARG"];
  }
  const race = state.race;
  if (race === null || !race.active) {
    return ["ERR NO_RACE"];
  }
  const cars = state.cars;
  let applied = 0;
  let winner = null;
  while (applied < ticks) {
    if (!race.active) {
      break;
    }
    applyTick(cars, race);
    applied += 1;
    winner = resolveFinish(state, race);
  }
  const out = ["OK STEP " + applied];
  if (winner !== null) {
    out.push("FINISH " + winner + " " + race.time);
  }
  return out;
}

module.exports = {
  BOOST_TICKS,
  MAX_NITRO,
  doInit,
  doCar,
  doRace,
  doNitro,
  applyTick,
  resolveFinish,
  doStep,
};
