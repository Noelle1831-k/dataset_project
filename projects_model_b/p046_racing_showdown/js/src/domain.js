"use strict";

const MODES = ["PACE", "ATTACK", "CONSERVE"];
const MODE_MULT = { PACE: 100, ATTACK: 112, CONSERVE: 86 };
const MODE_COST = { PACE: 6, ATTACK: 9, CONSERVE: 3 };
const ACTIVE = "ACTIVE";
const FINISHED = "FINISHED";
const MAX_CARS = 128;

function createConfig(track, laps, surface) {
  return { track, laps, surface };
}

function totalDistance(config) {
  return config.track * config.laps;
}

function createCar(cid, team, speed, grip, boost, mode, aggression) {
  return {
    cid, team, speed, grip, boost, mode, aggression,
    dist: 0, lap: 0, energy: 100, score: 0, status: ACTIVE, finishPos: 0,
  };
}

function validCarFields(speed, grip, boost, aggression) {
  return speed >= 1 && speed <= 100 && grip >= 1 && grip <= 100 &&
    boost >= 1 && boost <= 100 && aggression >= 0 && aggression <= 100;
}

function powerRating(car) {
  return car.speed + Math.floor((car.grip * 2) / 5) + Math.floor(car.boost / 5);
}

function modeMultiplier(mode) {
  return MODE_MULT[mode] || 100;
}

function modeEnergyCost(mode) {
  return MODE_COST[mode] || 6;
}

function tickDelta(car, config) {
  const base = powerRating(car);
  const surfaceMod = 100 + Math.floor(config.surface / 4);
  const aggressionMod = 100 + Math.floor(car.aggression / 20);
  return Math.floor((base * surfaceMod * aggressionMod * modeMultiplier(car.mode)) / 1000000);
}

function obstacleLoss(car) {
  return 8 + Math.floor((100 - car.grip) / 10);
}

function finishBonus(position) {
  return Math.max(0, 400 - (position - 1) * 60);
}

function createRaceState(config) {
  return { config, cars: [], tick: 0, finishOrder: [] };
}

module.exports = {
  MODES, ACTIVE, FINISHED, MAX_CARS, createConfig, totalDistance,
  createCar, validCarFields, powerRating, modeMultiplier, modeEnergyCost,
  tickDelta, obstacleLoss, finishBonus, createRaceState,
};
