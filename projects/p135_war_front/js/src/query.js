"use strict";

const { inRange } = require("./parser");
const store = require("./store");
const ranking = require("./ranking");

function stateLines(world) {
  const lines = [];
  lines.push("STATE " + world.turn + " " + world.turnLimit + " " + world.gold + " "
    + world.supply + " " + world.reserve + " " + store.controlledCount(world));
  for (const sec of world.sectors) {
    lines.push("SECTOR " + sec.id + " " + sec.enemy + " " + sec.own + " "
      + store.statusOf(sec));
  }
  return lines;
}

function sectorLines(world, sid) {
  if (!inRange(sid, 1, world.sectors.length)) {
    return ["ERR SECTOR"];
  }
  const sec = store.sectorAt(world, sid);
  if (sec === null) {
    return ["ERR SECTOR"];
  }
  return ["SECTOR " + sec.id + " " + sec.enemy + " " + sec.own + " "
    + store.statusOf(sec) + " " + store.powerOf(sec) + " " + store.threatOf(sec)];
}

function topLines(world, k) {
  if (!inRange(k, 1, world.sectors.length)) {
    return ["ERR RANGE"];
  }
  return ranking.topLines(world, k);
}

function queryLines(world, kind, value) {
  if (kind === "SECTOR") {
    return sectorLines(world, value);
  }
  if (kind === "TOP") {
    return topLines(world, value);
  }
  return ["ERR ARGS"];
}

module.exports = { stateLines, sectorLines, topLines, queryLines };
