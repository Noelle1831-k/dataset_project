"use strict";

const history = require("./history");
const parser = require("./parser");
const { Car, Track, Lap } = require("./store");

function lapTimeMs(track, car, boosted) {
  const segBase = Math.floor(track.lengthM / track.corners);
  const remainder = track.lengthM % track.corners;
  let total = 0;
  for (let index = 0; index < track.corners; index += 1) {
    let segLen = segBase;
    if (index === track.corners - 1) {
      segLen += remainder;
    }
    const resistance = ((index * 37 + track.corners * 11) % 100) + 20;
    let speed = Math.floor((car.top * (240 - resistance)) / 240);
    speed += Math.floor(car.accel / 4);
    speed += Math.floor((car.grip * 3) / 10);
    if (boosted) {
      speed = Math.floor((speed * 5) / 4);
    }
    if (speed < 1) {
      speed = 1;
    }
    total += Math.floor((segLen * 3600) / speed);
  }
  return total;
}

function cmdCar(store, stack, tokens) {
  if (tokens.length !== 6) {
    return ["ERR ARGS"];
  }
  const cid = parser.parseIdArg(tokens, 1);
  if (cid.error !== null) {
    return [cid.error];
  }
  const top = parser.parseIntArg(tokens, 2, 50, 500);
  if (top.error !== null) {
    return [top.error];
  }
  const accel = parser.parseIntArg(tokens, 3, 10, 200);
  if (accel.error !== null) {
    return [accel.error];
  }
  const grip = parser.parseIntArg(tokens, 4, 10, 200);
  if (grip.error !== null) {
    return [grip.error];
  }
  const boosts = parser.parseIntArg(tokens, 5, 0, 10);
  if (boosts.error !== null) {
    return [boosts.error];
  }
  const status = store.addCar(new Car(cid.id, top.value, accel.value, grip.value, boosts.value));
  if (status !== null) {
    return [status];
  }
  stack.record(new history.Action("CAR", cid.id, ""));
  return ["OK CAR " + cid.id];
}

function cmdTrack(store, stack, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARGS"];
  }
  const tid = parser.parseIdArg(tokens, 1);
  if (tid.error !== null) {
    return [tid.error];
  }
  const lengthM = parser.parseIntArg(tokens, 2, 100, 10000);
  if (lengthM.error !== null) {
    return [lengthM.error];
  }
  const corners = parser.parseIntArg(tokens, 3, 1, 20);
  if (corners.error !== null) {
    return [corners.error];
  }
  const status = store.addTrack(new Track(tid.id, lengthM.value, corners.value));
  if (status !== null) {
    return [status];
  }
  stack.record(new history.Action("TRACK", tid.id, ""));
  return ["OK TRACK " + tid.id];
}

function cmdRun(store, stack, tokens) {
  if (tokens.length !== 4) {
    return ["ERR ARGS"];
  }
  const cid = parser.parseIdArg(tokens, 1);
  if (cid.error !== null) {
    return [cid.error];
  }
  const tid = parser.parseIdArg(tokens, 2);
  if (tid.error !== null) {
    return [tid.error];
  }
  const car = store.findCar(cid.id);
  if (car === null) {
    return ["ERR NO_CAR"];
  }
  const track = store.findTrack(tid.id);
  if (track === null) {
    return ["ERR NO_TRACK"];
  }
  const boost = parser.parseIntArg(tokens, 3, 0, 1);
  if (boost.error !== null) {
    return [boost.error];
  }
  if (boost.value === 1 && car.boosts <= 0) {
    return ["ERR NO_BOOST"];
  }
  const prevBest = car.bestMs;
  const boosted = boost.value === 1;
  if (boosted) {
    car.boosts -= 1;
  }
  const elapsed = lapTimeMs(track, car, boosted);
  const status = store.addLap(new Lap(cid.id, tid.id, elapsed, boosted, 0));
  if (status !== null) {
    if (boosted) {
      car.boosts += 1;
    }
    return [status];
  }
  car.laps += 1;
  if (car.bestMs < 0 || elapsed < car.bestMs) {
    car.bestMs = elapsed;
  }
  stack.record(new history.Action("RUN", cid.id, tid.id, prevBest, boosted));
  return ["LAP " + cid.id + " " + tid.id + " " + elapsed + " " + car.boosts];
}

module.exports = { lapTimeMs, cmdCar, cmdTrack, cmdRun };
