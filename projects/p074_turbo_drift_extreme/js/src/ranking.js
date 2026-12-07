"use strict";
// Deterministic multi-key ranking and top-K listing.

function compareCars(a, b) {
  if (a.score !== b.score) {
    return b.score - a.score;
  }
  if (a.combo !== b.combo) {
    return b.combo - a.combo;
  }
  return a.id - b.id;
}

function ranked(world) {
  const cars = world.cars.slice();
  cars.sort(compareCars);
  return cars;
}

function topK(world, top) {
  const out = [];
  const cars = ranked(world);
  for (let i = 0; i < cars.length; i += 1) {
    if (out.length >= top) {
      break;
    }
    out.push(cars[i]);
  }
  return out;
}

function rankLines(world, top) {
  const lines = [];
  const cars = topK(world, top);
  for (let i = 0; i < cars.length; i += 1) {
    const car = cars[i];
    lines.push("RANK " + (i + 1) + " " + car.id + " " + car.name + " " + car.score);
  }
  lines.push("END " + cars.length);
  return lines;
}

function bestCar(world) {
  const cars = ranked(world);
  if (cars.length === 0) {
    return null;
  }
  return cars[0];
}

module.exports = { compareCars, ranked, topK, rankLines, bestCar };
