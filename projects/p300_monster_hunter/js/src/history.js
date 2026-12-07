"use strict";

const store = require("./store");

function capture(world) {
  return {
    roster: store.cloneRoster(world),
    totalReward: world.totalReward,
    totalDamage: world.totalDamage,
    tracks: world.tracks,
    hunted: world.hunted,
    escaped: world.escaped,
  };
}

function restore(world, snapshot) {
  world.roster = snapshot.roster.map((mon) => Object.assign({}, mon));
  world.totalReward = snapshot.totalReward;
  world.totalDamage = snapshot.totalDamage;
  world.tracks = snapshot.tracks;
  world.hunted = snapshot.hunted;
  world.escaped = snapshot.escaped;
}

function record(world) {
  world.history.push(capture(world));
  if (world.history.length > store.MAX_UNDO) {
    world.history.shift();
  }
  return world.history.length;
}

function rollback(world, steps) {
  let popped = 0;
  while (popped < steps && world.history.length > 0) {
    const snapshot = world.history.pop();
    restore(world, snapshot);
    popped += 1;
  }
  if (popped > 0) {
    world.undos += popped;
  }
  return ["OK UNDO " + popped];
}

module.exports = { capture, restore, record, rollback };
