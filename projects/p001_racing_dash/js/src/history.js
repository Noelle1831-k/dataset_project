"use strict";

const { DashError } = require("./parser");
const { makeCar, Race } = require("./store");

const MAX_DEPTH = 256;

function snapshot(race) {
  if (race === null) {
    return null;
  }
  const cars = {};
  for (const carId of race.order) {
    const car = race.cars.get(carId);
    cars[carId] = {
      speed: car.speed,
      boost: car.boost,
      nos: car.nos,
      lane: car.lane,
      pos: car.pos,
      status: car.status,
      traffic_hits: car.traffic_hits,
      ticks: car.ticks,
    };
  }
  return {
    length: race.length,
    tick: race.tick,
    order: race.order.slice(),
    cars,
  };
}

function restore(world, data) {
  if (data === null) {
    world.race = null;
    return;
  }
  const race = new Race(data.length);
  race.tick = data.tick;
  for (const carId of data.order) {
    const saved = data.cars[carId];
    const car = makeCar(carId, saved.speed, saved.boost, saved.nos, saved.lane);
    car.pos = saved.pos;
    car.status = saved.status;
    car.traffic_hits = saved.traffic_hits;
    car.ticks = saved.ticks;
    race.add(car);
  }
  world.race = race;
}

function push(world, label) {
  const entry = { label, state: snapshot(world.race) };
  world.undoStack.push(entry);
  while (world.undoStack.length > MAX_DEPTH) {
    world.undoStack.shift();
  }
}

function undo(world) {
  if (world.undoStack.length === 0) {
    throw new DashError("ERR NO_UNDO");
  }
  const entry = world.undoStack.pop();
  restore(world, entry.state);
  return entry.label;
}

function depth(world) {
  return world.undoStack.length;
}

module.exports = { MAX_DEPTH, snapshot, restore, push, undo, depth };
