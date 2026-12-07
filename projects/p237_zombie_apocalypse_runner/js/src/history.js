"use strict";

const { ParseError } = require("./parser");
const { SNAP_LIMIT, Survivor } = require("./store");

function capture(world) {
  const rows = [];
  for (const s of world.survivors) {
    rows.push([s.sid, s.char, s.zone, s.hp, s.maxHp, s.stam, s.maxStam,
      s.atk, s.deff, s.supply, s.score, s.alive]);
  }
  return { tick: world.tick, escaped: world.escaped, threat: world.threat.slice(), rows: rows };
}

function push(world) {
  world.snaps.push(capture(world));
  if (world.snaps.length > SNAP_LIMIT) {
    world.snaps.shift();
  }
}

function discard(world) {
  if (world.snaps.length > 0) {
    world.snaps.pop();
  }
}

function rebuild(world, rows) {
  world.survivors = [];
  world.index = new Map();
  for (const row of rows) {
    const s = new Survivor(row[0], row[1], row[2]);
    s.hp = row[3];
    s.maxHp = row[4];
    s.stam = row[5];
    s.maxStam = row[6];
    s.atk = row[7];
    s.deff = row[8];
    s.supply = row[9];
    s.score = row[10];
    s.alive = row[11];
    world.index.set(s.sid, world.survivors.length);
    world.survivors.push(s);
  }
}

function cmdUndo(world, tokens) {
  if (tokens.length !== 1) {
    throw new ParseError("ARG");
  }
  if (world.snaps.length === 0) {
    throw new ParseError("NOUNDO");
  }
  const snap = world.snaps.pop();
  world.tick = snap.tick;
  world.escaped = snap.escaped;
  world.threat = snap.threat.slice();
  rebuild(world, snap.rows);
  return "UNDO " + world.tick + " " + world.snaps.length;
}

module.exports = { capture, push, discard, rebuild, cmdUndo };
