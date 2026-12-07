"use strict";

// Fixed track/vehicle catalogs and the mutable garage state.

const MAX_DRIVERS = 16;
const MAX_SNAPSHOTS = 32;
const NO_TIME = -1;

const TRACK_ROWS = [
  ["city", 900, 120],
  ["desert", 1120, 260],
  ["alpine", 1300, 200],
  ["coast", 1010, 150],
];

const VEHICLE_ROWS = [
  ["bolt", 20, 90, 40],
  ["comet", -30, 130, 60],
  ["titan", 70, 80, 30],
  ["viper", -60, 160, 70],
];

function trackRow(name) {
  for (const row of TRACK_ROWS) {
    if (row[0] === name) {
      return { id: row[0], base_ms: row[1], hazard_bp: row[2] };
    }
  }
  return null;
}

function vehicleRow(name) {
  for (const row of VEHICLE_ROWS) {
    if (row[0] === name) {
      return { id: row[0], pace: row[1], power: row[2], capacity: row[3] };
    }
  }
  return null;
}

function newDriver(did, vehicle, skill, consistency) {
  return {
    id: did,
    vehicle: vehicle,
    skill: skill,
    consistency: consistency,
    boost: 0,
    runs: 0,
    best_total: NO_TIME,
    best_lap: NO_TIME,
    clean_laps: 0,
  };
}

function newGarage() {
  return { track: null, laps: 0, drivers: [], snapshots: [] };
}

function findDriver(garage, did) {
  for (const drv of garage.drivers) {
    if (drv.id === did) {
      return drv;
    }
  }
  return null;
}

function removeDriver(garage, did) {
  for (let i = 0; i < garage.drivers.length; i += 1) {
    if (garage.drivers[i].id === did) {
      garage.drivers.splice(i, 1);
      return true;
    }
  }
  return false;
}

module.exports = {
  MAX_DRIVERS, MAX_SNAPSHOTS, NO_TIME, TRACK_ROWS, VEHICLE_ROWS,
  trackRow, vehicleRow, newDriver, newGarage, findDriver, removeDriver,
};
