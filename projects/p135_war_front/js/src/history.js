"use strict";

const { MAX_HISTORY } = require("./store");

function capture(world) {
  const rows = [];
  for (const sec of world.sectors) {
    rows.push([sec.id, sec.enemy, sec.own]);
  }
  return {
    gold: world.gold,
    supply: world.supply,
    turn: world.turn,
    reserve: world.reserve,
    rows: rows,
  };
}

function apply(world, snap) {
  world.gold = snap.gold;
  world.supply = snap.supply;
  world.turn = snap.turn;
  world.reserve = snap.reserve;
  world.sectors = [];
  for (const row of snap.rows) {
    world.sectors.push({ id: row[0], enemy: row[1], own: row[2] });
  }
}

function record(world) {
  if (!world.initialized) {
    return 0;
  }
  world.history.push(capture(world));
  while (world.history.length > MAX_HISTORY) {
    world.history.shift();
  }
  return world.history.length;
}

function undo(world) {
  if (world.history.length === 0) {
    return null;
  }
  const snap = world.history.pop();
  apply(world, snap);
  return { depth: world.history.length, turn: world.turn };
}

function depth(world) {
  return world.history.length;
}

module.exports = { capture, apply, record, undo, depth };
