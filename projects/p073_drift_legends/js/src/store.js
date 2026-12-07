"use strict";

const CARS = [
  { id: "ae86", grip: 620, power: 130, mass: 940 },
  { id: "rx7", grip: 700, power: 280, mass: 1180 },
  { id: "silvia", grip: 660, power: 205, mass: 1060 },
  { id: "supra", grip: 640, power: 320, mass: 1420 },
];

const TRACKS = [
  { id: "coastline", bonus: 0, corners: [[42, 3], [55, 5], [38, 2], [62, 6], [48, 4]] },
  { id: "harbor", bonus: 120, corners: [[35, 2], [50, 4], [68, 7], [44, 3]] },
  { id: "canyon", bonus: 60, corners: [[58, 6], [40, 3], [70, 8], [36, 2], [52, 5], [46, 4]] },
  { id: "nightfall", bonus: 200, corners: [[64, 7], [30, 2], [54, 5], [72, 9], [41, 3]] },
];

const UNDO_DEPTH = 48;
const RUN_LIMIT = 512;

function findCar(carId) {
  for (const car of CARS) {
    if (car.id === carId) {
      return car;
    }
  }
  return null;
}

function findTrack(trackId) {
  for (const track of TRACKS) {
    if (track.id === trackId) {
      return track;
    }
  }
  return null;
}

function cornerOf(track, index) {
  const corners = track.corners;
  return corners[index % corners.length];
}

function newSession(car, track, fuel) {
  return {
    car: car.id,
    track: track.id,
    fuelCap: fuel,
    fuel: fuel,
    gripBp: 10000,
    powerBp: 10000,
    weightBp: 10000,
    score: 0,
    combo: 0,
    maxCombo: 0,
    drifts: 0,
    cornerIndex: 0,
    history: [],
  };
}

function snapshot(session, kind) {
  return {
    kind: kind,
    score: session.score,
    combo: session.combo,
    maxCombo: session.maxCombo,
    fuel: session.fuel,
    drifts: session.drifts,
    cornerIndex: session.cornerIndex,
    gripBp: session.gripBp,
    powerBp: session.powerBp,
    weightBp: session.weightBp,
  };
}

function pushHistory(session, record) {
  const stack = session.history;
  while (stack.length >= UNDO_DEPTH) {
    stack.shift();
  }
  stack.push(record);
}

class Garage {
  constructor() {
    this.runs = [];
    this.nextId = 1;
  }

  archive(run) {
    if (this.runs.length >= RUN_LIMIT) {
      return null;
    }
    const entry = Object.assign({}, run);
    entry.runId = this.nextId;
    this.nextId += 1;
    this.runs.push(entry);
    return entry;
  }

  drop(runId) {
    for (let pos = 0; pos < this.runs.length; pos += 1) {
      if (this.runs[pos].runId === runId) {
        return this.runs.splice(pos, 1)[0];
      }
    }
    return null;
  }
}

module.exports = {
  CARS,
  TRACKS,
  UNDO_DEPTH,
  RUN_LIMIT,
  findCar,
  findTrack,
  cornerOf,
  newSession,
  snapshot,
  pushHistory,
  Garage,
};
