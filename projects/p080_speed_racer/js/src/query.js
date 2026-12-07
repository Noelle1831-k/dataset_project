"use strict";

// Listing, lookup and score projection queries.

const analytics = require("./analytics");
const parser = require("./parser");
const store = require("./store");

function carLine(car) {
  const mode = parser.MODES[car.mode];
  return "CAR " + car.cid + " " + car.hp + " " + car.mass + " " + car.grip +
    " " + mode + " " + car.tuned;
}

function queryCars(state) {
  const keys = Object.keys(state.cars).sort();
  const lines = ["CARS " + keys.length];
  for (let i = 0; i < keys.length; i += 1) {
    lines.push(carLine(state.cars[keys[i]]));
  }
  return lines;
}

function queryCar(state, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const car = store.getCar(state, args[0]);
  if (car === null) {
    return ["ERR NO_CAR"];
  }
  return [carLine(car)];
}

function queryRaces(state, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const car = store.getCar(state, args[0]);
  if (car === null) {
    return ["ERR NO_CAR"];
  }
  const rows = store.racesFor(state, car.cid);
  rows.sort((left, right) => left.rid - right.rid);
  const lines = ["RACES " + rows.length];
  for (let i = 0; i < rows.length; i += 1) {
    const race = rows[i];
    const track = parser.TRACKS[race.track];
    lines.push("RACE " + race.rid + " " + track + " " + race.ticks + " " + race.laps +
      " " + race.total);
  }
  return lines;
}

function queryScore(state, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const car = store.getCar(state, args[0]);
  if (car === null) {
    return ["ERR NO_CAR"];
  }
  const race = analytics.bestRace(state, car.cid);
  if (race === null) {
    return ["ERR NO_DATA"];
  }
  const score = analytics.raceScore(race.total, car.mass);
  return ["SCORE " + car.cid + " " + score + " " + race.total];
}

function cmdQuery(state, args) {
  if (args.length === 0) {
    return ["ERR SYNTAX"];
  }
  const verb = args[0].toUpperCase();
  if (verb === "CARS") {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    return queryCars(state);
  }
  if (verb === "CAR") {
    return queryCar(state, args.slice(1));
  }
  if (verb === "RACES") {
    return queryRaces(state, args.slice(1));
  }
  if (verb === "SCORE") {
    return queryScore(state, args.slice(1));
  }
  return ["ERR SYNTAX"];
}

module.exports = { carLine, queryCars, queryCar, queryRaces, queryScore, cmdQuery };
