"use strict";
// State transitions: car creation, drift resolution and tick advancement.

const store = require("./store");

const VALID_TIERS = [1, 2, 3, 4];
const SPIN_QUALITY = 20;
const CLEAN_QUALITY = 90;
const COMBO_BOOST = 3;

function addCar(world, cid, name, grip, power) {
  if (store.findCar(world, cid) >= 0) {
    return "DUP_ID";
  }
  if (store.isFull(world)) {
    return "CAPACITY";
  }
  world.cars.push(store.makeCar(cid, name, grip, power));
  return null;
}

function baseGain(car, tier, quality) {
  const raw = tier * quality * (car.grip + car.power);
  return Math.floor(raw / 100);
}

function applyDrift(world, car, tier, quality) {
  let gain = baseGain(car, tier, quality);
  if (car.combo >= COMBO_BOOST) {
    gain = gain * 2;
  }
  car.drifts += 1;
  if (quality < SPIN_QUALITY) {
    gain = Math.floor(gain / 2);
    car.combo = 0;
    car.state = "SPIN";
    car.spins += 1;
  } else {
    car.combo += 1;
    car.state = "DRIFT";
    if (quality >= CLEAN_QUALITY) {
      gain = gain + tier * 5;
    }
  }
  car.score += gain;
  return gain;
}

function advanceTick(world) {
  world.tick += 1;
  for (let i = 0; i < world.cars.length; i += 1) {
    const car = world.cars[i];
    if (car.state === "SPIN") {
      car.state = "READY";
      continue;
    }
    if (car.combo > 0) {
      car.combo -= 1;
    }
    if (car.combo === 0 && car.state === "DRIFT") {
      car.state = "READY";
    }
  }
  return world.tick;
}

function stepWorld(world, n) {
  for (let step = 0; step < n; step += 1) {
    advanceTick(world);
  }
  return world.tick;
}

module.exports = { VALID_TIERS, SPIN_QUALITY, CLEAN_QUALITY, COMBO_BOOST, addCar, baseGain, applyDrift, advanceTick, stepWorld };
