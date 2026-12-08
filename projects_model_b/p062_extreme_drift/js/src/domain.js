"use strict";

const { LexError } = require("./lexer");

const TRACKS = {
  COAST: [150, 240, 30, 60, 100],
  CANYON: [170, 280, 35, 65, 112],
  HARBOR: [120, 200, 25, 50, 95],
  ALPINE: [140, 230, 40, 70, 108],
  NEON: [200, 320, 30, 55, 120],
};

const CAR_BPS = { RWD: 125, AWD: 110, FWD: 100 };
const CLASSES = ["RWD", "AWD", "FWD"];
const TIER_ELITE = 10000000;
const TIER_PRO = 1000000;
const MAX_DRIVERS = 64;
const MAX_HISTORY = 256;

function clamp(value, lo, hi) {
  if (value < lo) {
    return lo;
  }
  if (value > hi) {
    return hi;
  }
  return value;
}

function trackProfile(code) {
  const profile = TRACKS[code];
  if (profile === undefined) {
    throw new LexError("ARG");
  }
  return profile;
}

function createDriver(id, carClass, grip, power) {
  if (CAR_BPS[carClass] === undefined) {
    throw new LexError("ARG");
  }
  if (grip < 0 || grip > 1000 || power < 0 || power > 1000) {
    throw new LexError("RANGE");
  }
  return { id, carClass, grip, power, runs: 0, total: 0, best: 0, spins: 0, grade: "NONE" };
}

function tierFor(total) {
  if (total >= TIER_ELITE) {
    return "ELITE";
  }
  if (total >= TIER_PRO) {
    return "PRO";
  }
  return "ROOKIE";
}

function controlValue(driver, profile, angle, taps) {
  const loAngle = profile[2];
  const hiAngle = profile[3];
  let control = 1000;
  if (angle < loAngle) {
    control -= (loAngle - angle) * 25;
  } else if (angle > hiAngle) {
    control -= (angle - hiAngle) * 25;
  }
  control -= Math.abs(taps - 3) * 60;
  control -= Math.max(0, 400 - driver.grip) * 2;
  control -= Math.max(0, 350 - driver.power) * 2;
  return clamp(control, 0, 1000);
}

function scoreRun(driver, session, sector, speed, angle, taps) {
  const profile = trackProfile(session.track);
  const loSpeed = profile[0];
  const hiSpeed = profile[1];
  const trackMult = profile[4];
  const control = controlValue(driver, profile, angle, taps);
  const inBand = speed >= loSpeed && speed <= hiSpeed;
  let bonus = 30;
  if (!inBand) {
    const dist = speed < loSpeed ? loSpeed - speed : speed - hiSpeed;
    bonus = Math.max(-80, -Math.floor((dist * 3) / 2));
  }
  const smult = 100 + bonus;
  let score = Math.floor((speed * (200 + control) * smult) / 100);
  score = Math.floor((score * trackMult) / 100);
  score = Math.floor((score * (100 + (sector - 1) * 15)) / 100);
  score = Math.floor((score * CAR_BPS[driver.carClass]) / 100);
  score = Math.floor((score * (600 + driver.grip)) / 1000);
  score = Math.floor((score * (600 + driver.power)) / 1000);
  score = Math.floor((score * (800 + session.surfaceGrip)) / 1000);
  const spin = (driver.grip < 250 && speed > 200) || taps > 7 || angle > 80 || angle < 10;
  if (spin) {
    return { score: Math.floor(score / 2), grade: "SPIN", spin: true };
  }
  if (control >= 900 && inBand && taps === 3) {
    return { score: Math.floor((score * 125) / 100), grade: "PERFECT", spin: false };
  }
  if (control >= 700) {
    return { score: Math.floor((score * 110) / 100), grade: "CLEAN", spin: false };
  }
  return { score, grade: "MESSY", spin: false };
}

module.exports = {
  TRACKS,
  CAR_BPS,
  CLASSES,
  TIER_ELITE,
  TIER_PRO,
  MAX_DRIVERS,
  MAX_HISTORY,
  clamp,
  trackProfile,
  createDriver,
  tierFor,
  controlValue,
  scoreRun,
};
