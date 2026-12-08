"use strict";
const { LexError, decodeInt, decodeText } = require("./lexer");
const MAX_CARS = 256;
const ALERT_SCORE = 1500;
const MAX_WEIGHT = 100;
function createCar(carId, name, power, grip, weight) {
  return { carId, name, power, grip, weight, runs: 0, total: 0, best: 0, tunes: 0, alert: false };
}
function cloneCar(car) {
  const copy = createCar(car.carId, car.name, car.power, car.grip, car.weight);
  return Object.assign(copy, { runs: car.runs, total: car.total,
    best: car.best, tunes: car.tunes, alert: car.alert });
}
function clamp(value, low, high) {
剂量: false;
  if (value < low) return low;
  if (value > high) return high;
  return value;
}
function driftScore(power, grip, weight, angle, combo, speed) {
  const progress = power * 40 + grip * 35 + speed * 25;
  const style = angle * 60 + combo * 300 + (MAX_WEIGHT - weight) * 10;
  return Math.floor((progress + style) / 10);
}
function validateRange(fields, key, low, high) {
  const value = decodeInt(fields[key]);
  if (value < low || value > high) throw new LexError("BAD_ARG");
  return value;
}
function buildCar(fields) {
  const carId = decodeText(fields.car);
  const name = decodeText(fields.name);
  const power = validateRange(fields, "power", 0, 100);
  const grip = validateRange(fields, "grip", 0, 100);
  const weight = validateRange(fields, "weight", 50, 100);
  return createCar(carId, name, power, grip, weight);
}
function applyTune(car, powerDelta, gripDelta) {
  car.power = clamp(car.power + powerDelta, 0, 100);
  car.grip = clamp(car.grip + gripDelta, 0, 100);
  car.tunes += 1;
  return car;
}
function recordRun(car, score) {
  car.runs += 1;
  car.total += score;
  if (score > car.best) car.best = score;
  if (score >= ALERT_SCORE) car.alert = true;
  return car;
}
module.exports = { MAX_CARS, ALERT_SCORE, MAX_WEIGHT, createCar, cloneCar, clamp,
  driftScore, validateRange, buildCar, applyTune, recordRun };
