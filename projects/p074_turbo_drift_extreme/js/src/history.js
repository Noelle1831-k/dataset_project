"use strict";
// Undo stack: world snapshots, recording and inverse replay.

const store = require("./store");

function snapshot(world) {
  return { tick: world.tick, cars: store.cloneCars(world.cars) };
}

function record(world) {
  const stack = world.history;
  stack.push(snapshot(world));
  let extra = stack.length - store.MAX_HISTORY;
  while (extra > 0) {
    stack.shift();
    extra -= 1;
  }
  return stack.length;
}

function restore(world, snap) {
  world.tick = snap.tick;
  world.cars = store.cloneCars(snap.cars);
  return world;
}

function depth(world) {
  return world.history.length;
}

function undo(world, k) {
  const stack = world.history;
  if (stack.length === 0) {
    return "UNDO_EMPTY";
  }
  if (k < 1 || k > stack.length) {
    return "BAD_ARGS";
  }
  let replay = null;
  for (let i = 0; i < k; i += 1) {
    replay = stack.pop();
    restore(world, replay);
  }
  return null;
}

function clear(world) {
  world.history = [];
}

module.exports = { snapshot, record, restore, depth, undo, clear };
