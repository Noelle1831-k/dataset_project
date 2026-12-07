"use strict";

// Race state containers: vehicle registry, hazard table and undo snapshots.

const { compareIds } = require("./parser");

const MAX_VEHICLES = 128;
const MAX_HAZARDS = 256;
const UNDO_LIMIT = 64;

function makeVehicle(vid, accel, handling, mass, energy) {
  return {
    id: vid,
    accel: accel,
    handling: handling,
    mass: mass,
    pos: 0,
    speed: 0,
    energy: energy,
    spins: 0,
    status: "READY",
    finishTick: 0,
  };
}

function cloneVehicle(veh) {
  return {
    id: veh.id,
    accel: veh.accel,
    handling: veh.handling,
    mass: veh.mass,
    pos: veh.pos,
    speed: veh.speed,
    energy: veh.energy,
    spins: veh.spins,
    status: veh.status,
    finishTick: veh.finishTick,
  };
}

class RaceState {
  constructor() {
    this.initialized = false;
    this.trackLen = 0;
    this.baseEnergy = 0;
    this.tick = 0;
    this.totalSteps = 0;
    this.vehicles = new Map();
    this.hazards = new Map();
    this.undo = [];
  }

  reset(trackLen, energy) {
    this.initialized = true;
    this.trackLen = trackLen;
    this.baseEnergy = energy;
    this.tick = 0;
    this.totalSteps = 0;
    this.vehicles = new Map();
    this.hazards = new Map();
    this.undo = [];
  }

  find(vid) {
    return this.vehicles.get(vid);
  }

  add(vid, accel, handling, mass) {
    if (this.vehicles.has(vid)) {
      return "ERR DUP";
    }
    if (this.vehicles.size >= MAX_VEHICLES) {
      return "ERR RANGE";
    }
    this.vehicles.set(vid, makeVehicle(vid, accel, handling, mass, this.baseEnergy));
    return "OK";
  }

  hazardLevel(sector) {
    if (this.hazards.has(sector)) {
      return this.hazards.get(sector);
    }
    return 0;
  }

  setHazard(sector, level) {
    const old = this.hazardLevel(sector);
    if (level > old) {
      this.hazards.set(sector, level);
    }
  }

  capture(label) {
    const snap = {
      label: label,
      trackLen: this.trackLen,
      baseEnergy: this.baseEnergy,
      tick: this.tick,
      totalSteps: this.totalSteps,
      vehicles: [],
      hazards: [],
    };
    const keys = this.ids();
    for (let i = 0; i < keys.length; i += 1) {
      snap.vehicles.push(cloneVehicle(this.vehicles.get(keys[i])));
    }
    const sectors = Array.from(this.hazards.keys()).sort((a, b) => a - b);
    for (let k = 0; k < sectors.length; k += 1) {
      snap.hazards.push([sectors[k], this.hazards.get(sectors[k])]);
    }
    this.undo.push(snap);
    while (this.undo.length > UNDO_LIMIT) {
      this.undo.shift();
    }
  }

  restore() {
    if (this.undo.length === 0) {
      return null;
    }
    const snap = this.undo.pop();
    this.trackLen = snap.trackLen;
    this.baseEnergy = snap.baseEnergy;
    this.tick = snap.tick;
    this.totalSteps = snap.totalSteps;
    this.vehicles = new Map();
    for (let i = 0; i < snap.vehicles.length; i += 1) {
      const veh = snap.vehicles[i];
      this.vehicles.set(veh.id, cloneVehicle(veh));
    }
    this.hazards = new Map();
    for (let k = 0; k < snap.hazards.length; k += 1) {
      this.hazards.set(snap.hazards[k][0], snap.hazards[k][1]);
    }
    return snap.label;
  }

  ids() {
    return Array.from(this.vehicles.keys()).sort(compareIds);
  }
}

function vehicleScore(veh, trackLen) {
  let value = veh.pos * 100 + veh.speed * 10 + veh.energy * 2 - veh.spins * 50;
  if (veh.status === "FINISHED") {
    value += trackLen * 50 + 5000 - veh.finishTick * 10;
  }
  return value < 0 ? 0 : value;
}

module.exports = {
  MAX_VEHICLES,
  MAX_HAZARDS,
  UNDO_LIMIT,
  RaceState,
  makeVehicle,
  cloneVehicle,
  vehicleScore,
};
