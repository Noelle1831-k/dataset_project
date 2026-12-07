"use strict";

const CAPACITY = 512;

function snapshot(game) {
  const troops = [];
  const owner = [];
  for (const terr of game.territories) {
    troops.push(terr.troops);
    owner.push(terr.owner);
  }
  const gold = [];
  for (const emp of game.empires) {
    gold.push(emp.gold);
  }
  return {
    count: game.count,
    emp: game.empires.length,
    tick: game.tick,
    troops: troops,
    owner: owner,
    gold: gold,
  };
}

function push(game) {
  if (game.history.length >= CAPACITY) {
    game.history.shift();
  }
  game.history.push(snapshot(game));
}

function clear(game) {
  game.history = [];
}

function restore(game, snap) {
  if (game.territories.length !== snap.count) {
    game.reset(snap.count);
  }
  game.tick = snap.tick;
  for (let pos = 0; pos < snap.count; pos += 1) {
    const terr = game.territories[pos];
    terr.troops = snap.troops[pos];
    terr.owner = snap.owner[pos];
  }
  while (game.empires.length > snap.emp) {
    game.empires.pop();
  }
  for (let pos = 0; pos < game.empires.length; pos += 1) {
    game.empires[pos].gold = snap.gold[pos];
  }
  game.ready = true;
}

function undo(game, steps) {
  if (game.history.length < steps) {
    return false;
  }
  for (let step = 0; step < steps; step += 1) {
    const snap = game.history.pop();
    restore(game, snap);
  }
  return true;
}

module.exports = { CAPACITY, snapshot, push, clear, restore, undo };
