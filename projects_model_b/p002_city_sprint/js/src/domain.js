"use strict";

const CARS = ["VIPER", "PHANTOM", "COMET", "TITAN"];
const STATUSES = ["READY", "RACED", "PENALTY", "BANNED"];
const WEATHERS = ["DRY", "WET"];
const CAR_FACTOR = { VIPER: 0, PHANTOM: 40, COMET: -25, TITAN: 60 };
const BAN_LIMIT = 100;

function createRacer(id, car, pace, grip) {
  const racer = {
    id, car, pace, grip, status: "READY",
    score: 0, penalty: 0, bestMs: -1, runs: 0,
  };
  if (!validRacer(racer)) throw new Error("invalid racer");
  return racer;
}

function validRacer(racer) {
  return CARS.includes(racer.car) && STATUSES.includes(racer.status)
    && racer.pace >= 0 && racer.pace <= 100
    && racer.grip >= 0 && racer.grip <= 100
    && racer.score >= 0 && racer.penalty >= 0 && racer.runs >= 0;
}

function netOf(racer) {
  return racer.score - racer.penalty;
}

function lapMillis(racer, traffic, weather) {
  let value = 2000 + traffic * 12 + (100 - racer.pace) * 18;
  value += (100 - racer.grip) * 10 + CAR_FACTOR[racer.car];
  if (weather === "WET") value += 180 + (100 - racer.grip) * 7 + traffic * 3;
  return value;
}

function raceTime(racer, laps, traffic, weather) {
  return lapMillis(racer, traffic, weather) * laps;
}

function awardPoints(totalMs) {
  return Math.max(0, 1200 - Math.floor(totalMs / 8));
}

module.exports = {
  CARS, STATUSES, WEATHERS, BAN_LIMIT,
  createRacer, validRacer, netOf, lapMillis, raceTime, awardPoints,
};
