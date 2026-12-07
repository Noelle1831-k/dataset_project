"use strict";

// Validated state transitions for setup, tuning and race execution.

const history = require("./history");
const parser = require("./parser");
const store = require("./store");

function doInit(garage, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const track = parser.parseTrack(tokens[1]);
  if (track === null) {
    return "ERR BAD_TRACK";
  }
  const laps = parser.parseInt10(tokens[2], 1, 50);
  if (laps === null) {
    return "ERR BAD_LAPS";
  }
  garage.track = track;
  garage.laps = laps;
  garage.drivers = [];
  garage.snapshots = [];
  return `OK INIT ${track} ${laps}`;
}

function doAdd(garage, tokens) {
  if (tokens.length !== 5) {
    return "ERR SYNTAX";
  }
  if (garage.track === null) {
    return "ERR NO_RACE";
  }
  const did = parser.parseId(tokens[1], 16);
  if (did === null) {
    return "ERR BAD_ID";
  }
  const vehicle = parser.parseVehicle(tokens[2]);
  if (vehicle === null) {
    return "ERR BAD_VEHICLE";
  }
  const skill = parser.parseInt10(tokens[3], 0, 100);
  if (skill === null) {
    return "ERR BAD_SKILL";
  }
  const consistency = parser.parseInt10(tokens[4], 0, 100);
  if (consistency === null) {
    return "ERR BAD_CONSISTENCY";
  }
  if (store.findDriver(garage, did) !== null) {
    return "ERR DUP_ID";
  }
  if (garage.drivers.length >= store.MAX_DRIVERS) {
    return "ERR CAPACITY";
  }
  history.push(garage);
  garage.drivers.push(store.newDriver(did, vehicle, skill, consistency));
  return `OK ADD ${did} ${vehicle}`;
}

function doTune(garage, tokens) {
  if (tokens.length !== 4) {
    return "ERR SYNTAX";
  }
  const did = parser.parseId(tokens[1], 16);
  if (did === null) {
    return "ERR BAD_ID";
  }
  const drv = store.findDriver(garage, did);
  if (drv === null) {
    return "ERR NOT_FOUND";
  }
  const skill = parser.parseInt10(tokens[2], 0, 100);
  if (skill === null) {
    return "ERR BAD_SKILL";
  }
  const consistency = parser.parseInt10(tokens[3], 0, 100);
  if (consistency === null) {
    return "ERR BAD_CONSISTENCY";
  }
  history.push(garage);
  drv.skill = skill;
  drv.consistency = consistency;
  return `OK TUNE ${did} ${skill} ${consistency}`;
}

function doBoost(garage, tokens) {
  if (tokens.length !== 3) {
    return "ERR SYNTAX";
  }
  const did = parser.parseId(tokens[1], 16);
  if (did === null) {
    return "ERR BAD_ID";
  }
  const drv = store.findDriver(garage, did);
  if (drv === null) {
    return "ERR NOT_FOUND";
  }
  const amount = parser.parseInt10(tokens[2], 1, 100);
  if (amount === null) {
    return "ERR BAD_AMOUNT";
  }
  const row = store.vehicleRow(drv.vehicle);
  history.push(garage);
  let total = drv.boost + amount;
  if (total > row.capacity) {
    total = row.capacity;
  }
  drv.boost = total;
  return `OK BOOST ${did} ${total}`;
}

function simulateLaps(track, row, drv, laps) {
  let seed = 0;
  for (const ch of drv.id) {
    seed = (seed * 31 + ch.charCodeAt(0)) % 997;
  }
  let energy = drv.boost;
  let total = 0;
  let best = store.NO_TIME;
  let clean = 0;
  let lap = 1;
  while (lap <= laps) {
    let lapMs = track.base_ms + row.pace + (100 - drv.skill) * 3;
    const drift = (lap * 37 + seed) % (101 - drv.consistency);
    lapMs += drift * 2;
    let used = 0;
    if (energy >= 20 && lap % 2 === 1) {
      energy -= 20;
      used = 1;
      lapMs -= row.power;
    }
    if (lapMs < 60) {
      lapMs = 60;
    }
    const hazard = (lap * 131 + seed * 7 + track.hazard_bp) % 1000;
    if (hazard < track.hazard_bp && used === 0) {
      lapMs += 80 + Math.floor(track.hazard_bp / 4);
    } else {
      clean += 1;
    }
    total += lapMs;
    if (best < 0 || lapMs < best) {
      best = lapMs;
    }
    lap += 1;
  }
  return { total: total, best: best, clean: clean, energy: energy };
}

function doRun(garage, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const did = parser.parseId(tokens[1], 16);
  if (did === null) {
    return "ERR BAD_ID";
  }
  if (garage.track === null) {
    return "ERR NO_RACE";
  }
  const drv = store.findDriver(garage, did);
  if (drv === null) {
    return "ERR NOT_FOUND";
  }
  const track = store.trackRow(garage.track);
  const row = store.vehicleRow(drv.vehicle);
  history.push(garage);
  const sim = simulateLaps(track, row, drv, garage.laps);
  drv.boost = sim.energy;
  drv.runs += 1;
  drv.clean_laps += sim.clean;
  if (drv.best_total < 0 || sim.total < drv.best_total) {
    drv.best_total = sim.total;
  }
  if (drv.best_lap < 0 || sim.best < drv.best_lap) {
    drv.best_lap = sim.best;
  }
  return `OK RUN ${did} ${sim.total} ${sim.best} ${sim.clean}`;
}

function doDrop(garage, tokens) {
  if (tokens.length !== 2) {
    return "ERR SYNTAX";
  }
  const did = parser.parseId(tokens[1], 16);
  if (did === null) {
    return "ERR BAD_ID";
  }
  if (store.findDriver(garage, did) === null) {
    return "ERR NOT_FOUND";
  }
  history.push(garage);
  store.removeDriver(garage, did);
  return `OK DROP ${did}`;
}

module.exports = { doInit, doAdd, doTune, doBoost, doRun, doDrop, simulateLaps };
