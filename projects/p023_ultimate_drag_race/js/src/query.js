"use strict";

const LANE_COUNT = 2;

function laneCar(cars, race, lane) {
  if (lane === 0) {
    return cars[race.ia];
  }
  return cars[race.ib];
}

function laneValue(race, lane, fieldA, fieldB) {
  if (lane === 0) {
    return race[fieldA];
  }
  return race[fieldB];
}

function formatLane(cars, race, lane) {
  const car = laneCar(cars, race, lane);
  const pos = laneValue(race, lane, "posA", "posB");
  const speed = laneValue(race, lane, "spdA", "spdB");
  const boost = laneValue(race, lane, "boostA", "boostB");
  return "LANE " + car.id + " " + pos + " " + speed + " " + boost + " " + car.nitro;
}

function doState(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const trackLen = state.trackLen;
  const race = state.race;
  if (trackLen <= 0 && race === null) {
    return ["STATE IDLE 0"];
  }
  const out = [];
  if (race === null) {
    out.push("STATE IDLE " + trackLen);
    return out;
  }
  if (race.active) {
    out.push("STATE ACTIVE " + trackLen + " " + race.ticks);
  } else {
    out.push("STATE DONE " + trackLen + " " + race.winner + " " + race.time);
  }
  for (let lane = 0; lane < LANE_COUNT; lane += 1) {
    out.push(formatLane(state.cars, race, lane));
  }
  return out;
}

module.exports = {
  LANE_COUNT,
  laneCar,
  laneValue,
  formatLane,
  doState,
};
