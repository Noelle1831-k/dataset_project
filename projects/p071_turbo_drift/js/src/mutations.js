"use strict";

const { inRange, parseIntStrict, isValidId } = require("./parser");
const { recordDrift } = require("./history");

function cmdInit(tokens, store) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const track = parseIntStrict(tokens[1]);
  const grip = parseIntStrict(tokens[2]);
  if (!inRange(track, 10, 10000) || !inRange(grip, 1, 100)) {
    return "ERR ARG";
  }
  store.reset(track, grip);
  return `OK INIT track=${track} grip=${grip}`;
}

function cmdCar(tokens, store) {
  if (!store.ready) {
    return "ERR NO_INIT";
  }
  if (tokens.length !== 2 && tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const cid = tokens[1];
  if (!isValidId(cid)) {
    return "ERR ARG";
  }
  if (tokens.length === 2) {
    const removed = store.removeCar(cid);
    if (removed === null) {
      return "ERR CAR_ACTIVE";
    }
    if (!removed) {
      return "ERR NO_CAR";
    }
    return `OK CAR id=${cid} mode=remove`;
  }
  const power = parseIntStrict(tokens[2]);
  const grip = parseIntStrict(tokens[3]);
  if (!inRange(power, 1, 1000) || !inRange(grip, 1, 100)) {
    return "ERR ARG";
  }
  const made = store.addCar(cid, power, grip);
  if (made === null) {
    return "ERR LIMIT";
  }
  return `OK CAR id=${cid} power=${power} grip=${grip} mode=${made.mode}`;
}

function cmdSelect(tokens, store) {
  if (!store.ready) {
    return "ERR NO_INIT";
  }
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const cid = tokens[1];
  if (!isValidId(cid)) {
    return "ERR ARG";
  }
  if (store.findCar(cid) === undefined) {
    return "ERR NO_CAR";
  }
  store.active = cid;
  return `OK SELECT id=${cid} pos=${store.pos}`;
}

function cmdDrift(tokens, store) {
  if (!store.ready) {
    return "ERR NO_INIT";
  }
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const speed = parseIntStrict(tokens[1]);
  const angle = parseIntStrict(tokens[2]);
  const ticks = parseIntStrict(tokens[3]);
  if (!inRange(speed, 1, 300) || !inRange(angle, 1, 90) || !inRange(ticks, 1, 20)) {
    return "ERR ARG";
  }
  if (store.active === null || store.findCar(store.active) === undefined) {
    return "ERR NO_CAR";
  }
  const car = store.findCar(store.active);
  let move = Math.floor(((speed + 10) * ticks) / 20);
  if (move < ticks) {
    move = ticks;
  }
  if (store.pos + move > store.track) {
    return "ERR TRACK_END";
  }
  recordDrift(store, car);
  const startScore = store.score;
  store.pos += move;
  store.seq += 1;
  const eventSeq = store.seq;
  for (let tick = 0; tick < ticks; tick += 1) {
    let base = Math.floor((speed * (angle + 10) * (car.grip + store.grip)) / 500);
    if (store.tire >= 80) {
      base = Math.floor((base * 3) / 4);
    }
    store.combo += 1;
    if (store.combo > 10) {
      store.combo = 10;
    }
    store.score += base + store.combo * 10;
    let wear = Math.floor((speed + angle) / 60);
    if (wear < 1) {
      wear = 1;
    }
    store.tire += wear;
    if (store.tire > 100) {
      store.tire = 100;
    }
  }
  if (store.pos === store.track) {
    store.score += 500 + store.combo * 25;
  }
  const gain = store.score - startScore;
  store.events.push({
    seq: eventSeq, car: car.id, speed, angle, ticks, gain, end: store.pos,
  });
  if (gain > car.best) {
    car.best = gain;
  }
  car.runs += 1;
  return `OK DRIFT seq=${eventSeq} car=${car.id} gain=${gain} pos=${store.pos} score=${store.score} combo=${store.combo} tire=${store.tire}`;
}

module.exports = { cmdInit, cmdCar, cmdSelect, cmdDrift };
