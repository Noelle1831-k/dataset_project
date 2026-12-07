"use strict";

const MODE_PAST = "PAST";
const MODE_PLANNED = "PLANNED";
const MODES = [MODE_PAST, MODE_PLANNED];
const SCORE_CAP = 10000;
const SCORE_UNIT = 25;
const DAYS_MIN = 1;
const DAYS_MAX = 45;
const BUDGET_MIN = 0;
const BUDGET_MAX = 60000;
const ID_MIN = 3;
const ID_MAX = 12;
const DEST_MIN = 1;
const DEST_MAX = 20;

class AppError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function computeScore(budget, days) {
  if (days <= 0) {
    return 0;
  }
  const daily = Math.floor(budget / days);
  return Math.min(SCORE_CAP, daily * SCORE_UNIT);
}

function createTrip(tripId, dest, days, budget, mode) {
  return { tripId, dest, days, budget, mode, score: computeScore(budget, days) };
}

function cloneTrip(trip) {
  return createTrip(trip.tripId, trip.dest, trip.days, trip.budget, trip.mode);
}

function parseMode(text) {
  if (!MODES.includes(text)) {
    throw new AppError("ARG");
  }
  return text;
}

function buildTrip(tripId, dest, days, budget, mode) {
  if (!MODES.includes(mode)) {
    throw new AppError("ARG");
  }
  if (days < DAYS_MIN || days > DAYS_MAX) {
    throw new AppError("RANGE");
  }
  if (budget < BUDGET_MIN || budget > BUDGET_MAX) {
    throw new AppError("RANGE");
  }
  return createTrip(tripId, dest, days, budget, mode);
}

module.exports = {
  MODE_PAST, MODE_PLANNED, MODES, SCORE_CAP, SCORE_UNIT,
  DAYS_MIN, DAYS_MAX, BUDGET_MIN, BUDGET_MAX, ID_MIN, ID_MAX, DEST_MIN, DEST_MAX,
  AppError, computeScore, createTrip, cloneTrip, parseMode, buildTrip,
};
