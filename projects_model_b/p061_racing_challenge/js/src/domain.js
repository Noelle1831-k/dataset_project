"use strict";

const TRACKS = Object.freeze(["city", "desert", "alpine"]);
const VEHICLES = Object.freeze(["bolt", "comet", "titan"]);
const STATUSES = Object.freeze(["active", "finished"]);
const VEHICLE_PACE = Object.freeze({ bolt: 25, comet: 23, titan: 21 });
const TRACK_MOD = Object.freeze({ city: 4, desert: 0, alpine: -3 });
const MAX_PROGRESS = 10000;

function createRacer(racerId, track, vehicle, skill = 50, fuel = 100, boost = 0) {
  // Entity construction is centralized so journal clones share one shape.
  const racer = {
    racerId,
    track,
    vehicle,
    skill,
    fuel,
    boost,
    progress: 0,
    status: "active",
    elapsed: 0,
    finishTick: 0,
  };
  if (!invariant(racer)) {
    throw new Error("invalid racer invariant");
  }
  return racer;
}

function cloneRacer(racer) {
  return { ...racer };
}

function invariant(racer) {
  return (
    TRACKS.includes(racer.track) &&
    VEHICLES.includes(racer.vehicle) &&
    STATUSES.includes(racer.status) &&
    racer.skill >= 0 && racer.skill <= 100 &&
    racer.fuel >= 0 && racer.fuel <= 1000 &&
    racer.boost >= 0 && racer.boost <= 20 &&
    racer.progress >= 0 && racer.progress <= MAX_PROGRESS
  );
}

function isActive(racer) {
  return racer.status === "active";
}

function tickPower(racer) {
  // Fuel and boost are spent before progress changes.
  let pace = VEHICLE_PACE[racer.vehicle] + TRACK_MOD[racer.track];
  pace += Math.floor(racer.skill / 10);
  if (racer.fuel >= 5) {
    racer.fuel -= 5;
  } else {
    racer.fuel = 0;
    pace = Math.floor(pace / 2);
    if (pace < 1) {
      pace = 1;
    }
  }
  if (racer.boost > 0 && racer.fuel >= 10) {
    pace += 15;
    racer.fuel -= 10;
    racer.boost -= 1;
  }
  return pace;
}

function advanceOne(racer, tick) {
  if (!isActive(racer)) {
    return;
  }
  racer.elapsed += 1;
  racer.progress = Math.min(MAX_PROGRESS, racer.progress + tickPower(racer));
  if (racer.progress >= MAX_PROGRESS) {
    racer.progress = MAX_PROGRESS;
    racer.status = "finished";
    racer.finishTick = tick;
  }
}

function racerLine(racer) {
  return (
    `id=${racer.racerId} progress=${racer.progress} status=${racer.status} ` +
    `track=${racer.track} vehicle=${racer.vehicle}`
  );
}

module.exports = {
  TRACKS,
  VEHICLES,
  STATUSES,
  MAX_PROGRESS,
  createRacer,
  cloneRacer,
  invariant,
  isActive,
  tickPower,
  advanceOne,
  racerLine,
};
