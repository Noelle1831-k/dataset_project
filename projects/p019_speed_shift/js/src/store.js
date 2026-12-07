"use strict";

const parser = require("./parser");

const MAX_CARS = 64;
const MAX_TRACKS = 32;
const MAX_RACES = 512;

function newEngine() {
  return { cars: [], tracks: [], races: [], nextRace: 1, history: [] };
}

function cloneCar(car) {
  return {
    id: car.id,
    top: car.top,
    accel: car.accel,
    handling: car.handling,
    races: car.races,
    best: car.best,
    wear: car.wear,
    time: car.time,
  };
}

function cloneTrack(track) {
  return {
    id: track.id,
    length: track.length,
    corners: track.corners,
    runs: track.runs,
  };
}

function cloneRace(race) {
  return {
    id: race.id,
    seq: race.seq,
    car: race.car,
    track: race.track,
    time: race.time,
    score: race.score,
    shifts: race.shifts,
    wear: race.wear,
    distance: race.distance,
    gears: race.gears.slice(),
  };
}

function findCar(engine, carId) {
  for (let i = 0; i < engine.cars.length; i += 1) {
    if (engine.cars[i].id === carId) {
      return engine.cars[i];
    }
  }
  return undefined;
}

function findTrack(engine, trackId) {
  for (let i = 0; i < engine.tracks.length; i += 1) {
    if (engine.tracks[i].id === trackId) {
      return engine.tracks[i];
    }
  }
  return undefined;
}

function findRace(engine, raceId) {
  for (let i = 0; i < engine.races.length; i += 1) {
    if (engine.races[i].id === raceId) {
      return engine.races[i];
    }
  }
  return undefined;
}

function snapshot(engine) {
  const result = { cars: [], tracks: [], races: [], nextRace: engine.nextRace };
  for (let i = 0; i < engine.cars.length; i += 1) {
    result.cars.push(cloneCar(engine.cars[i]));
  }
  for (let i = 0; i < engine.tracks.length; i += 1) {
    result.tracks.push(cloneTrack(engine.tracks[i]));
  }
  for (let i = 0; i < engine.races.length; i += 1) {
    result.races.push(cloneRace(engine.races[i]));
  }
  return result;
}

function restore(engine, snap) {
  engine.nextRace = snap.nextRace;
  engine.cars = [];
  engine.tracks = [];
  engine.races = [];
  for (let i = 0; i < snap.cars.length; i += 1) {
    engine.cars.push(cloneCar(snap.cars[i]));
  }
  for (let i = 0; i < snap.tracks.length; i += 1) {
    engine.tracks.push(cloneTrack(snap.tracks[i]));
  }
  for (let i = 0; i < snap.races.length; i += 1) {
    engine.races.push(cloneRace(snap.races[i]));
  }
}

function addCar(engine, carId, top, accel, handling) {
  if (engine.cars.length >= MAX_CARS) {
    throw new parser.CliError("CAPACITY");
  }
  const car = {
    id: carId,
    top: top,
    accel: accel,
    handling: handling,
    races: 0,
    best: 0,
    wear: 0,
    time: 0,
  };
  engine.cars.push(car);
  return car;
}

function addTrack(engine, trackId, length, corners) {
  if (engine.tracks.length >= MAX_TRACKS) {
    throw new parser.CliError("CAPACITY");
  }
  const track = { id: trackId, length: length, corners: corners, runs: 0 };
  engine.tracks.push(track);
  return track;
}

function addRace(engine, record) {
  if (engine.races.length >= MAX_RACES) {
    throw new parser.CliError("CAPACITY");
  }
  record.seq = engine.nextRace;
  record.id = "R" + engine.nextRace;
  engine.nextRace += 1;
  engine.races.push(record);
  return record;
}

module.exports = {
  MAX_CARS,
  MAX_TRACKS,
  MAX_RACES,
  newEngine,
  findCar,
  findTrack,
  findRace,
  snapshot,
  restore,
  addCar,
  addTrack,
  addRace,
};
