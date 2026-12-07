"use strict";

const parser = require("./parser");

function cmdQuery(store, stack, tokens) {
  if (tokens.length !== 2) {
    return ["ERR ARGS"];
  }
  const cid = parser.parseIdArg(tokens, 1);
  if (cid.error !== null) {
    return [cid.error];
  }
  const car = store.findCar(cid.id);
  if (car === null) {
    return ["ERR NO_CAR"];
  }
  const best = car.bestMs < 0 ? "-" : String(car.bestMs);
  let line = "CAR " + cid.id;
  line += " top=" + car.top;
  line += " accel=" + car.accel;
  line += " grip=" + car.grip;
  line += " boosts=" + car.boosts;
  line += " laps=" + car.laps;
  line += " best=" + best;
  return [line];
}

function trackEntries(store, tid) {
  const pairs = [];
  for (let i = 0; i < store.laps.length; i += 1) {
    const lap = store.laps[i];
    if (lap.tid !== tid) {
      continue;
    }
    const seen = pairs.find((pair) => pair[1] === lap.cid);
    if (seen === undefined) {
      pairs.push([lap.ms, lap.cid]);
    } else if (lap.ms < seen[0]) {
      seen[0] = lap.ms;
    }
  }
  const entries = [];
  for (let i = 0; i < pairs.length; i += 1) {
    entries.push([pairs[i][0], pairs[i][1]]);
  }
  return entries;
}

function lapsInRange(store, lowMs, highMs) {
  const picked = [];
  for (let i = 0; i < store.laps.length; i += 1) {
    const lap = store.laps[i];
    if (lap.ms < lowMs || lap.ms > highMs) {
      continue;
    }
    picked.push(lap);
  }
  return picked;
}

function countLapsFor(store, cid) {
  let total = 0;
  for (let i = 0; i < store.laps.length; i += 1) {
    if (store.laps[i].cid === cid) {
      total += 1;
    }
  }
  return total;
}

module.exports = { cmdQuery, trackEntries, lapsInRange, countLapsFor };
