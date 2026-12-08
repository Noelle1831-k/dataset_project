"use strict";

const CAR_MODELS = ["APEX", "VORTEX", "NOVA", "PHANTOM"];
const ROOKIE = "ROOKIE";
const PRO = "PRO";
const ACE = "ACE";

function normalizeId(value) {
  if (value.length < 1 || value.length > 24) return null;
  const text = value.toUpperCase();
  for (const ch of text) {
    if (!((ch >= "A" && ch <= "Z") || (ch >= "0" && ch <= "9") || ch === "_")) return null;
  }
  return text;
}

function normalizeCar(value) {
  const text = value.toUpperCase();
  return CAR_MODELS.includes(text) ? text : null;
}

function scoreFor(speed, grip, boost, laps) {
  return Math.floor(((speed * 5 + grip * 3 + boost * 2) * laps) / 10);
}

function lapFor(speed, grip, boost) {
  return Math.floor(100000 / (speed + grip + boost));
}

function statusFor(points) {
  if (points >= 1000) return ACE;
  if (points >= 400) return PRO;
  return ROOKIE;
}

function createRacer(id, car, speed, grip) {
  return { id, car, speed, grip, runs: 0, points: 0, best: 0 };
}

function applyRun(racer, laps, boost) {
  const score = scoreFor(racer.speed, racer.grip, boost, laps);
  const lap = lapFor(racer.speed, racer.grip, boost);
  racer.runs += 1;
  racer.points += score;
  if (racer.best === 0 || lap < racer.best) racer.best = lap;
  return { id: racer.id, score, lap, points: racer.points, status: statusFor(racer.points) };
}

function snapshotRacer(racer) {
  return {
    id: racer.id,
    car: racer.car,
    speed: racer.speed,
    grip: racer.grip,
    runs: racer.runs,
    points: racer.points,
    best: racer.best,
  };
}

function restoreRacer(state) {
  return {
    id: state.id,
    car: state.car,
    speed: state.speed,
    grip: state.grip,
    runs: state.runs,
    points: state.points,
    best: state.best,
  };
}

module.exports = {
  CAR_MODELS,
  ROOKIE,
  PRO,
  ACE,
  normalizeId,
  normalizeCar,
  scoreFor,
  lapFor,
  statusFor,
  createRacer,
  applyRun,
  snapshotRacer,
  restoreRacer,
};
