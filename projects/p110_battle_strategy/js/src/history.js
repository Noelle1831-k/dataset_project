"use strict";

const MAX_HISTORY = 64;

function snapshot(world) {
  const units = [];
  for (const unit of world.units) {
    units.push(Object.assign({}, unit));
  }
  return {
    ready: world.ready,
    sectors: world.sectors,
    supplyTotal: world.supplyTotal,
    supplyLeft: world.supplyLeft,
    units,
  };
}

function restore(world, snap) {
  world.ready = snap.ready;
  world.sectors = snap.sectors;
  world.supplyTotal = snap.supplyTotal;
  world.supplyLeft = snap.supplyLeft;
  const units = [];
  for (const unit of snap.units) {
    units.push(Object.assign({}, unit));
  }
  world.units = units;
}

function push(history, world) {
  history.push(snapshot(world));
  while (history.length > MAX_HISTORY) {
    history.shift();
  }
}

function undo(world, history) {
  if (history.length === 0) {
    return null;
  }
  const snap = history.pop();
  restore(world, snap);
  return history.length;
}

module.exports = { MAX_HISTORY, snapshot, restore, push, undo };
