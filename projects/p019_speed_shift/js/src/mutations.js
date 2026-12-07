"use strict";

const parser = require("./parser");
const history = require("./history");
const store = require("./store");

function arity(tokens, low, high) {
  if (tokens.length < low) {
    throw new parser.CliError("BAD_ARG");
  }
  if (tokens.length > high) {
    throw new parser.CliError("EXTRA_ARGS");
  }
}

function splitSegments(length, count) {
  const base = Math.floor(length / count);
  const rem = length % count;
  const parts = [];
  for (let i = 0; i < count; i += 1) {
    if (i < rem) {
      parts.push(base + 1);
    } else {
      parts.push(base);
    }
  }
  return parts;
}

function isCurve(index, corners) {
  if (corners <= 0) {
    return false;
  }
  return (index * 5 + corners * 3) % 11 < 4;
}

function simulate(car, track, gears) {
  const parts = splitSegments(track.length, gears.length);
  let speed = Math.floor(car.top / 6);
  let shifts = 0;
  let total = 0;
  let maxGear = gears[0];
  for (let i = 0; i < gears.length; i += 1) {
    const gear = gears[i];
    if (i > 0 && gear !== gears[i - 1]) {
      shifts += 1;
    }
    if (gear > maxGear) {
      maxGear = gear;
    }
    const target = Math.floor(car.top * gear / 6);
    if (target > speed) {
      speed += Math.floor((target - speed) * car.accel / 100);
    } else if (target < speed) {
      speed -= Math.floor((speed - target) * car.handling / 100);
    }
    if (speed < 1) {
      speed = 1;
    }
    let segTime = Math.floor(parts[i] * 1000 / speed);
    if (isCurve(i, track.corners)) {
      const cap = Math.floor(car.top * (55 + car.handling) / 155);
      if (speed > cap) {
        speed = cap;
      }
      if (speed < 1) {
        speed = 1;
      }
      segTime = Math.floor(parts[i] * 1000 / speed);
      segTime += Math.floor(segTime * track.corners / 100);
    }
    total += segTime;
  }
  const avg = Math.floor(car.top * 60 / 100);
  const par = Math.floor(track.length * 1000 / avg);
  const ratio = Math.floor(total * 10000 / par);
  let base = 100000;
  if (ratio > 10000) {
    base = 100000 - (ratio - 10000) * 15;
    if (base < 0) {
      base = 0;
    }
  }
  const bonus = Math.floor(Math.floor(car.top * maxGear / 6) * car.handling / 100);
  let score = base + bonus - shifts * 2;
  if (score < 0) {
    score = 0;
  }
  const wear = shifts * 3 + track.corners * 2;
  return { time: total, score: score, shifts: shifts, wear: wear, maxGear: maxGear };
}

function carCommand(engine, tokens) {
  arity(tokens, 5, 5);
  const carId = parser.requireId(tokens[1], "BAD_ID");
  if (store.findCar(engine, carId) !== undefined) {
    throw new parser.CliError("DUP_CAR");
  }
  const top = parser.parseIntStrict(tokens[2], 30, 400, "BAD_ARG");
  const accel = parser.parseIntStrict(tokens[3], 1, 100, "BAD_ARG");
  const handling = parser.parseIntStrict(tokens[4], 1, 100, "BAD_ARG");
  history.record(engine, "CAR", carId);
  store.addCar(engine, carId, top, accel, handling);
  return ["OK CAR " + carId + " " + engine.cars.length];
}

function trackCommand(engine, tokens) {
  arity(tokens, 4, 4);
  const trackId = parser.requireId(tokens[1], "BAD_ID");
  if (store.findTrack(engine, trackId) !== undefined) {
    throw new parser.CliError("DUP_TRACK");
  }
  const length = parser.parseIntStrict(tokens[2], 100, 20000, "BAD_ARG");
  const corners = parser.parseIntStrict(tokens[3], 0, 60, "BAD_ARG");
  history.record(engine, "TRACK", trackId);
  store.addTrack(engine, trackId, length, corners);
  return ["OK TRACK " + trackId + " " + engine.tracks.length];
}

function runCommand(engine, tokens) {
  arity(tokens, 4, 3 + parser.MAX_SEGMENTS);
  const carId = parser.requireId(tokens[1], "BAD_ID");
  const trackId = parser.requireId(tokens[2], "BAD_ID");
  const car = store.findCar(engine, carId);
  if (car === undefined) {
    throw new parser.CliError("NO_CAR");
  }
  const track = store.findTrack(engine, trackId);
  if (track === undefined) {
    throw new parser.CliError("NO_TRACK");
  }
  const gears = parser.parseGears(tokens.slice(3));
  if (engine.races.length >= store.MAX_RACES) {
    throw new parser.CliError("CAPACITY");
  }
  const metrics = simulate(car, track, gears);
  history.record(engine, "RUN", carId);
  const record = {
    car: carId,
    track: trackId,
    time: metrics.time,
    score: metrics.score,
    shifts: metrics.shifts,
    wear: metrics.wear,
    gears: gears.slice(),
    distance: track.length,
  };
  store.addRace(engine, record);
  car.races += 1;
  car.wear += metrics.wear;
  car.time += metrics.time;
  if (metrics.score > car.best) {
    car.best = metrics.score;
  }
  track.runs += 1;
  return [
    "OK RACE " +
      record.id +
      " time=" +
      metrics.time +
      " score=" +
      metrics.score +
      " shifts=" +
      metrics.shifts +
      " wear=" +
      metrics.wear +
      " gear=" +
      metrics.maxGear,
  ];
}

module.exports = { arity, splitSegments, isCurve, simulate, carCommand, trackCommand, runCommand };
