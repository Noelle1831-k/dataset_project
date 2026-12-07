'use strict';

// Domain constants, vehicle records and integer-only rally physics.
const CLASSES = ['buggy', 'truck', 'rally'];
const WEATHERS = { dry: 0, wet: 1, mud: 2, snow: 3 };
const WEATHER_PENALTY = [0, 3500, 7000, 11000];
const CLASS_PENALTY = { rally: 0, buggy: 1000, truck: 2500 };

function createVehicle(id, name, klass, grip, power, mass, durability) {
  return { id, name, klass, grip, power, mass, durability, tunes: 0 };
}

function cloneVehicle(car) {
  return { ...car };
}

function validClass(text) {
  const value = text.toLowerCase();
  if (!CLASSES.includes(value)) throw new Error('BAD_CLASS');
  return value;
}

function validWeather(text) {
  const value = text.toLowerCase();
  if (!(value in WEATHERS)) throw new Error('BAD_WEATHER');
  return value;
}

function asciiSum(text) {
  let total = 0;
  for (let at = 0; at < text.length; at += 1) total += text.charCodeAt(at);
  return total;
}

function simulate(car, stage, weather, surface) {
  const code = WEATHERS[weather];
  const wear = surface * 8 + code * 5 + Math.floor(car.mass / 10);
  if (wear > car.durability) {
    return { id: car.id, stage, weather, time_ms: 0, wear, status: 'dnf' };
  }
  const jitter = (asciiSum(car.id) * 37 + stage * 97 + surface * 53) % 900;
  const timeMs = 54000 + surface * 2600 + (100 - car.grip) * 150 +
    (100 - car.power) * 110 + car.mass * 80 + WEATHER_PENALTY[code] +
    CLASS_PENALTY[car.klass] + jitter;
  return { id: car.id, stage, weather, time_ms: timeMs, wear, status: 'finished' };
}

module.exports = {
  CLASSES, WEATHERS, createVehicle, cloneVehicle, validClass, validWeather, simulate,
};
