"use strict";

// Filtering, listing and predicate matching over car records.

const { rankedCars } = require("./ranking");

function carLine(car) {
  return "CAR " + car.cid + " " + car.name + " grip=" + car.grip
    + " power=" + car.power + " damage=" + car.damage + " best=" + car.best
    + " runs=" + car.runs;
}

function listing(world, limit) {
  const picks = rankedCars(world);
  let cap = limit;
  if (cap > picks.length) {
    cap = picks.length;
  }
  const lines = [];
  let pos = 0;
  for (const car of picks) {
    pos += 1;
    if (pos > cap) {
      break;
    }
    lines.push("RANK " + pos + " " + car.cid + " " + car.name + " " + car.best);
  }
  return lines;
}

function matching(world, minBest) {
  const lines = [];
  for (const cid of world.orderedIds()) {
    const car = world.cars[String(cid)];
    if (car.best < minBest) {
      continue;
    }
    if (car.damage > 50) {
      continue;
    }
    lines.push(carLine(car));
  }
  return lines;
}

function lookupLine(world, cid) {
  const car = world.find(cid);
  if (car === null) {
    return null;
  }
  return carLine(car);
}

module.exports = { carLine, listing, matching, lookupLine };
