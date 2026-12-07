"use strict";

// Integer-only physics pipeline and aggregate statistics helpers.

const WEATHER_FACTORS = [10000, 7800, 5200];
const MODE_PENALTY = [2, 0, 5];
const TRACK_PENALTY = [0, 3, 0, 1];
const TRACK_GRIP_LOSS = [0, 0, 500, 0];

function effectiveGrip(grip, track) {
  const value = grip - TRACK_GRIP_LOSS[track];
  if (value < 0) {
    return 0;
  }
  return value;
}

function simulate(hp, mass, grip, mode, tuned, track, ticks, laps, weather) {
  const gripValue = effectiveGrip(grip, track);
  const base = Math.floor((hp * 1000) / mass);
  const gripSpeed = Math.floor((base * gripValue) / 10000);
  const factor = WEATHER_FACTORS[weather];
  const eff = Math.floor((gripSpeed * factor) / 10000);
  const tickGain = Math.floor((eff * 3) / 10) + tuned * 7;
  const penalty = MODE_PENALTY[mode] + TRACK_PENALTY[track];
  let distance = 0;
  let tick = 0;
  while (tick < ticks) {
    let net = tickGain - penalty;
    if (net < 0) {
      net = 0;
    }
    distance += net;
    tick += 1;
  }
  return distance * laps;
}

function raceScore(total, mass) {
  return Math.floor((total * 1000) / (mass + 100));
}

function weatherFor(state, track) {
  const override = state.overrides[track];
  if (override >= 0) {
    return override;
  }
  return state.weather;
}

function scoreOfRace(state, race) {
  const car = state.cars[race.cid];
  if (car === undefined) {
    return 0;
  }
  return raceScore(race.total, car.mass);
}

function bestRace(state, cid) {
  let best = null;
  for (let i = 0; i < state.races.length; i += 1) {
    const race = state.races[i];
    if (race.cid !== cid) {
      continue;
    }
    if (best === null) {
      best = race;
    } else if (race.total > best.total) {
      best = race;
    } else if (race.total === best.total && race.rid < best.rid) {
      best = race;
    }
  }
  return best;
}

function bestScore(state) {
  let best = -1;
  for (let i = 0; i < state.races.length; i += 1) {
    const value = scoreOfRace(state, state.races[i]);
    if (value > best) {
      best = value;
    }
  }
  return best > 0 ? best : 0;
}

function globalStats(state) {
  const count = state.races.length;
  let total = 0;
  for (let i = 0; i < state.races.length; i += 1) {
    total += state.races[i].total;
  }
  const avg = count > 0 ? Math.floor(total / count) : 0;
  const cars = Object.keys(state.cars).length;
  return { cars, count, total, avg, best: bestScore(state) };
}

function carStats(state, cid) {
  let count = 0;
  let total = 0;
  let best = 0;
  for (let i = 0; i < state.races.length; i += 1) {
    const race = state.races[i];
    if (race.cid !== cid) {
      continue;
    }
    count += 1;
    total += race.total;
    if (race.total > best) {
      best = race.total;
    }
  }
  const avg = count > 0 ? Math.floor(total / count) : 0;
  return { count, total, avg, best };
}

module.exports = {
  WEATHER_FACTORS,
  MODE_PENALTY,
  TRACK_PENALTY,
  effectiveGrip,
  simulate,
  raceScore,
  weatherFor,
  scoreOfRace,
  bestRace,
  bestScore,
  globalStats,
  carStats,
};
