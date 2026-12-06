"use strict";

const { MAX_ARMOR, MAX_PRI, MAX_REACH } = require("./parser");
const {
  makeTarget,
  addTarget,
  findTarget,
  targetValue,
} = require("./store");

function spawn(mission, tid, pos, pri, armor) {
  if (findTarget(mission, tid) !== null) {
    return { line: null, err: "ERR DUP_ID" };
  }
  if (pos < 0 || pos > mission.tiles) {
    return { line: null, err: "ERR BOUNDS" };
  }
  if (pri < 1 || pri > MAX_PRI || armor < 0 || armor > MAX_ARMOR) {
    return { line: null, err: "ERR RANGE" };
  }
  const t = makeTarget(tid, pos, pri, armor);
  addTarget(mission, t);
  return {
    line: `OK SPAWN id=${tid} pos=${pos} pri=${pri} armor=${armor} total=${mission.targets.length}`,
    err: null,
  };
}

function advance(mission, steps, silent) {
  if (steps === 0) {
    return { line: null, err: "ERR RANGE" };
  }
  const dist = steps > 0 ? steps : -steps;
  const targetPos = mission.pos + steps;
  if (targetPos < 0 || targetPos > mission.tiles) {
    return { line: null, err: "ERR BOUNDS" };
  }
  const cost = silent ? dist * 2 : dist;
  if (cost > mission.energy) {
    return { line: null, err: "ERR NO_ENERGY" };
  }
  mission.energy -= cost;
  mission.pos = targetPos;
  if (silent) {
    mission.combo += 1;
  } else {
    mission.noise += dist;
    mission.combo = 0;
  }
  const verb = silent ? "SNEAK" : "MOVE";
  return {
    line: `OK ${verb} pos=${mission.pos} energy=${mission.energy} noise=${mission.noise}`,
    err: null,
  };
}

function strike(mission, tid) {
  const t = findTarget(mission, tid);
  if (t === null) {
    return { line: null, err: "ERR NO_TARGET" };
  }
  if (!t.alive) {
    return { line: null, err: "ERR DEAD" };
  }
  let dist = mission.pos - t.pos;
  if (dist < 0) {
    dist = -dist;
  }
  if (dist > MAX_REACH) {
    return { line: null, err: "ERR OUT_OF_REACH" };
  }
  const cost = 1 + Math.floor(t.armor / 10);
  if (cost > mission.energy) {
    return { line: null, err: "ERR NO_ENERGY" };
  }
  mission.energy -= cost;
  mission.noise += t.pri;
  mission.combo += 1;
  t.alive = false;
  mission.kills += 1;
  const gained = targetValue(mission, t) + mission.combo * 10;
  mission.score += gained;
  return {
    line: `OK STRIKE id=${tid} score=${gained} combo=${mission.combo} total=${mission.score} energy=${mission.energy} noise=${mission.noise}`,
    err: null,
  };
}

module.exports = { spawn, advance, strike };
