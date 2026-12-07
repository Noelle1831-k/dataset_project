"use strict";

const parser = require("./parser");
const store = require("./store");

function simulate(car, trackLen, obstacles, powerups) {
  const stats = car.effective();
  const base = 40 + stats[0] * 3 - stats[2];
  const target = trackLen * 100;
  let dist = 0;
  let ticks = 0;
  while (dist < target) {
    ticks += 1;
    let gain = base + (stats[1] % 7);
    if (obstacles >= 2 && ticks % obstacles === 0) {
      gain -= Math.floor(ticks / obstacles) + obstacles;
    }
    if (powerups >= 2 && ticks % powerups === 0) {
      gain += stats[1] + 2;
    }
    if (gain < 1) {
      gain = 1;
    }
    dist += gain;
  }
  let score = 10000 - ticks * 7 + Math.floor(trackLen / 10);
  if (score < 0) {
    score = 0;
  }
  return [ticks, score, dist];
}

function cmdCar(garage, args) {
  const built = store.buildCar(args);
  if (built.code !== null) {
    return [parser.networkError(built.code), null];
  }
  if (garage.get(built.car.cid) !== null) {
    return ["ERR DUP_CAR", null];
  }
  garage.insert(built.car);
  const text = "OK CAR " + built.car.cid + " " + built.car.klass;
  return [text, { action: "CAR", id: built.car.cid }];
}

function cmdUpgrade(garage, args) {
  if (args.length !== 2) {
    return ["ERR BAD_ARG", null];
  }
  const delta = parser.parseInteger(args[1]);
  if (!parser.inRange(delta, 1, 5)) {
    return ["ERR BAD_ARG", null];
  }
  const car = garage.get(args[0]);
  if (car === null) {
    return ["ERR NO_CAR", null];
  }
  if (car.level + delta > 20) {
    return ["ERR CAP", null];
  }
  const previous = car.level;
  car.level = previous + delta;
  return [
    "OK UPGRADE " + car.cid + " " + car.level,
    { action: "UPGRADE", id: car.cid, prev: previous }
  ];
}

function cmdRace(garage, args) {
  if (args.length !== 4) {
    return ["ERR BAD_ARG", null];
  }
  const track = parser.parseInteger(args[1]);
  const obstacles = parser.parseInteger(args[2]);
  const powerups = parser.parseInteger(args[3]);
  if (!parser.inRange(track, 100, 2000)) {
    return ["ERR BAD_ARG", null];
  }
  if (!parser.inRange(obstacles, 0, 40)) {
    return ["ERR BAD_ARG", null];
  }
  if (!parser.inRange(powerups, 0, 40)) {
    return ["ERR BAD_ARG", null];
  }
  const car = garage.get(args[0]);
  if (car === null) {
    return ["ERR NO_CAR", null];
  }
  const result = simulate(car, track, obstacles, powerups);
  const entry = { id: car.cid, time: result[0], score: result[1], dist: result[2] };
  garage.addRace(entry);
  const text =
    "OK RACE " + car.cid + " time=" + result[0] + " score=" + result[1] + " dist=" + result[2];
  return [text, { action: "RACE" }];
}

function cmdFeat(garage, args) {
  if (args.length !== 2) {
    return ["ERR BAD_ARG", null];
  }
  const name = args[1];
  if (!parser.validFeat(name)) {
    return ["ERR BAD_FEAT", null];
  }
  const car = garage.get(args[0]);
  if (car === null) {
    return ["ERR NO_CAR", null];
  }
  if (car.slots >= 3) {
    return ["ERR FEAT_CAP", null];
  }
  const oldPower = car.power;
  const oldGrip = car.grip;
  const oldSlots = car.slots;
  if (name === "nitro") {
    car.power = Math.min(999, car.power + 2);
  } else if (name === "drift") {
    car.grip = Math.min(999, car.grip + 2);
  } else {
    car.power = Math.min(999, car.power + 1);
    car.grip = Math.min(999, car.grip + 1);
  }
  car.slots = oldSlots + 1;
  const text = "OK FEAT " + car.cid + " " + name + " slots=" + car.slots;
  return [
    text,
    { action: "FEAT", id: car.cid, power: oldPower, grip: oldGrip, slots: oldSlots }
  ];
}

module.exports = { simulate, cmdCar, cmdUpgrade, cmdRace, cmdFeat };
