"use strict";

const MAX_RACERS = 64;
const MAX_RUNS = 12;
const MAX_NITRO = 3;
const TICK_LIMIT = 200;

const CLASS_STREET = "STREET";
const CLASS_GRIP = "GRIP";
const CLASS_TOP_FUEL = "TOP_FUEL";

function createRacer(ident, accel, top, grip) {
  return {
    ident,
    accel,
    top,
    grip,
    nitro: 0,
    runs: [],
    totalRuns: 0,
    best: -1,
    bestScore: 0
  };
}

function copyRacer(racer) {
  return {
    ident: racer.ident,
    accel: racer.accel,
    top: racer.top,
    grip: racer.grip,
    nitro: racer.nitro,
    runs: racer.runs.slice(),
    totalRuns: racer.totalRuns,
    best: racer.best,
    bestScore: racer.bestScore
  };
}

function classify(accel, top, grip) {
  if (accel >= 80 && top >= 300) {
    return CLASS_TOP_FUEL;
  }
  if (grip >= 80) {
    return CLASS_GRIP;
  }
  return CLASS_STREET;
}

function scoreFor(track, ticks) {
  if (ticks <= 0) {
    return 0;
  }
  return Math.floor((track * 10000) / ticks);
}

function simulate(racer, track) {
  const step = racer.accel + Math.floor(racer.grip / 4);
  const cap = racer.top + 40;
  const boost = racer.nitro * 30;
  let speed = 0;
  let distance = 0;
  let ticks = 0;
  while (distance < track && ticks < TICK_LIMIT) {
    ticks += 1;
    speed = Math.min(cap + boost, speed + step);
    distance += speed;
  }
  return { ticks, distance };
}

function registerRun(racer, track) {
  const result = simulate(racer, track);
  const ticks = result.ticks;
  const score = scoreFor(track, ticks);
  racer.runs.push(ticks);
  if (racer.runs.length > MAX_RUNS) {
    racer.runs.shift();
  }
  racer.totalRuns += 1;
  if (racer.best < 0 || ticks < racer.best) {
    racer.best = ticks;
    racer.bestScore = score;
  }
  return { ticks, score };
}

module.exports = {
  MAX_RACERS,
  MAX_RUNS,
  MAX_NITRO,
  CLASS_STREET,
  CLASS_GRIP,
  CLASS_TOP_FUEL,
  createRacer,
  copyRacer,
  classify,
  scoreFor,
  simulate,
  registerRun
};
