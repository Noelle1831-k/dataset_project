"use strict";

const { Car, Track, Race, RaceCar } = require("./store");
const { toInt } = require("./parser");

const MAX_FIELD = 8;

function buildCar(tokens) {
  if (tokens.length !== 6) {
    return [null, "ARG"];
  }
  const cid = tokens[0];
  const vals = [];
  const bounds = [
    [tokens[1], 0, 400],
    [tokens[2], 0, 100],
    [tokens[3], 0, 100],
    [tokens[4], 100, 2000],
  ];
  for (const [tok, low, high] of bounds) {
    const num = toInt(tok);
    if (num === null) {
      return [null, "ARG"];
    }
    if (num < low || num > high) {
      return [null, "RANGE"];
    }
    vals.push(num);
  }
  return [new Car(cid, vals[0], vals[1], vals[2], vals[3], tokens[5]), null];
}

function buildTrack(tokens) {
  if (tokens.length !== 4) {
    return [null, "ARG"];
  }
  const tid = tokens[0];
  const vals = [];
  const bounds = [
    [tokens[1], 1, 100000],
    [tokens[2], 0, 100],
    [tokens[3], 0, 200],
  ];
  for (const [tok, low, high] of bounds) {
    const num = toInt(tok);
    if (num === null) {
      return [null, "ARG"];
    }
    if (num < low || num > high) {
      return [null, "RANGE"];
    }
    vals.push(num);
  }
  return [new Track(tid, vals[0], vals[1], vals[2]), null];
}

function buildRace(store, tokens) {
  if (tokens.length < 4) {
    return [null, "ARG"];
  }
  const rid = tokens[0];
  const tid = tokens[1];
  const count = toInt(tokens[2]);
  if (count === null) {
    return [null, "ARG"];
  }
  if (count < 1 || count > MAX_FIELD) {
    return [null, "RANGE"];
  }
  const field = tokens.slice(3);
  if (field.length !== count) {
    return [null, "ARG"];
  }
  if (!(tid in store.tracks)) {
    return [null, "NOENT"];
  }
  const seen = {};
  for (const cid of field) {
    if (cid in seen) {
      return [null, "DUP"];
    }
    seen[cid] = true;
    if (!(cid in store.cars)) {
      return [null, "NOENT"];
    }
  }
  const entries = [];
  for (const cid of field) {
    entries.push(new RaceCar(cid));
  }
  return [new Race(rid, tid, entries), null];
}

function effectiveSpeed(car, track, damage) {
  let eff = car.speed + car.accel * 3 + Math.floor(car.handling / 4);
  eff -= Math.floor(track.corners * (100 - car.handling) / 20);
  eff -= damage * 4;
  if (eff < 0) {
    eff = 0;
  }
  eff += Math.floor(eff * track.grip / 20000);
  if (eff < 0) {
    eff = 0;
  }
  return eff;
}

function damageGain(car, track, eff) {
  const raw = Math.floor(track.corners * (300 - car.handling) / 400) - 1;
  let gain = raw > 0 ? raw : 0;
  if (eff > 320) {
    gain += 2;
  }
  return gain;
}

function advance(store, race, steps) {
  for (let s = 0; s < steps; s += 1) {
    race.tick += 1;
    for (const rc of race.cars) {
      if (rc.finished) {
        continue;
      }
      const car = store.cars[rc.cid];
      const track = store.tracks[race.track];
      const eff = effectiveSpeed(car, track, rc.damage);
      rc.progress += eff;
      if (rc.progress >= track.length) {
        rc.progress = track.length;
        rc.finished = true;
      }
      const gain = damageGain(car, track, eff);
      rc.damage += gain;
      if (rc.damage > 100) {
        rc.damage = 100;
      }
    }
  }
  return leaderOf(race);
}

function leaderOf(race) {
  let best = null;
  for (const rc of race.cars) {
    if (best === null) {
      best = rc;
      continue;
    }
    if (rc.progress > best.progress) {
      best = rc;
    } else if (rc.progress === best.progress && rc.cid < best.cid) {
      best = rc;
    }
  }
  return best;
}

module.exports = { buildCar, buildTrack, buildRace, effectiveSpeed, damageGain, advance, leaderOf };
