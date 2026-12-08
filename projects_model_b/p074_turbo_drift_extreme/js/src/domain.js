"use strict";

const TRACK_MULT = Object.freeze({
  COAST: 100,
  HARBOR: 110,
  CANYON: 125,
  NIGHT: 90,
});
const MIN_ATTR = 0;
const MAX_ATTR = 100;

function normalizeCar(value) {
  if (typeof value !== "string" || value.length < 1 || value.length > 12) return null;
  if (!/^[A-Za-z0-9_]+$/.test(value)) return null;
  return value.toUpperCase();
}

function normalizeTrack(value) {
  if (typeof value !== "string") return null;
  const track = value.toUpperCase();
  return Object.prototype.hasOwnProperty.call(TRACK_MULT, track) ? track : null;
}

function createDriver(ident, car, grip, power, style) {
  return {
    ident: ident.toLowerCase(),
    car,
    grip,
    power,
    style,
    runs: 0,
    total: 0,
    best: 0,
  };
}

function scoreRun(driver, track, entry, angle, combo, clean) {
  const pressure = driver.grip + driver.power;
  const raw = Math.floor((entry * angle * (100 + pressure)) / 1000);
  const multiplier = TRACK_MULT[track];
  const technique = combo * (10 + driver.style);
  const control = clean === 1 ? entry : 0;
  return Math.floor((raw * multiplier) / 100) + technique + control;
}

function applyRun(driver, points) {
  driver.runs += 1;
  driver.total += points;
  if (points > driver.best) driver.best = points;
  return driver;
}

module.exports = {
  TRACK_MULT, MIN_ATTR, MAX_ATTR,
  normalizeCar, normalizeTrack, createDriver, scoreRun, applyRun,
};
