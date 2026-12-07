"use strict";

const MAX_SNAPSHOTS = 48;

function capture(world) {
  const fighters = [];
  for (let index = 0; index < world.fighters.length; index += 1) {
    fighters.push(world.fighters[index].clone());
  }
  return {
    fighters: fighters,
    points: world.points,
    unlocked: world.unlocked.slice(),
    count: fighters.length,
  };
}

function push(world) {
  if (world.snapshots.length >= MAX_SNAPSHOTS) {
    world.snapshots.shift();
  }
  world.snapshots.push(capture(world));
}

function depth(world) {
  return world.snapshots.length;
}

function restore(world, snapshot) {
  world.fighters = snapshot.fighters;
  world.points = snapshot.points;
  world.unlocked = snapshot.unlocked.slice();
}

function undo(world, steps) {
  let applied = 0;
  while (applied < steps && world.snapshots.length > 0) {
    const snapshot = world.snapshots.pop();
    restore(world, snapshot);
    applied += 1;
  }
  return applied;
}

function run(world, steps) {
  const applied = undo(world, steps);
  return "OK UNDO " + applied;
}

module.exports = { MAX_SNAPSHOTS, capture, push, depth, restore, undo, run };
