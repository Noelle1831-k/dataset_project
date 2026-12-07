"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function doInit(app, args) {
  if (args.length !== 3) {
    return ["ERR ARG_COUNT"];
  }
  const fuel = parser.parseInteger(args[2]);
  if (fuel === null) {
    return ["ERR ARG_TYPE"];
  }
  if (app.session !== null) {
    return ["ERR SESSION_ACTIVE"];
  }
  const car = store.findCar(args[0]);
  if (car === null) {
    return ["ERR UNKNOWN_CAR"];
  }
  const track = store.findTrack(args[1]);
  if (track === null) {
    return ["ERR UNKNOWN_TRACK"];
  }
  if (!parser.inRange(fuel, 40, 200)) {
    return ["ERR FUEL_RANGE"];
  }
  app.session = store.newSession(car, track, fuel);
  return ["INIT " + car.id + " " + track.id + " fuel=" + fuel];
}

function doSetup(app, args) {
  if (args.length !== 3) {
    return ["ERR ARG_COUNT"];
  }
  const values = parser.parseIntegers(args);
  if (values === null) {
    return ["ERR ARG_TYPE"];
  }
  if (app.session === null) {
    return ["ERR NO_SESSION"];
  }
  const result = mutations.applySetup(app.session, values[0], values[1], values[2]);
  if (result.err !== null) {
    return ["ERR " + result.err];
  }
  return ["SETUP grip=" + values[0] + " power=" + values[1] + " weight=" + values[2]];
}

function doDrift(app, args) {
  if (args.length !== 3) {
    return ["ERR ARG_COUNT"];
  }
  const values = parser.parseIntegers(args);
  if (values === null) {
    return ["ERR ARG_TYPE"];
  }
  if (app.session === null) {
    return ["ERR NO_SESSION"];
  }
  const car = store.findCar(app.session.car);
  const track = store.findTrack(app.session.track);
  const corner = app.session.cornerIndex;
  const result = mutations.applyDrift(app.session, car, track, values[0], values[1], values[2]);
  if (result.err !== null) {
    return ["ERR " + result.err];
  }
  return [
    "DRIFT score=" + result.info.gain +
      " total=" + app.session.score +
      " combo=" + app.session.combo +
      " fuel=" + app.session.fuel +
      " corner=" + corner,
  ];
}

function doUndo(app, args) {
  if (args.length !== 0) {
    return ["ERR ARG_COUNT"];
  }
  if (app.session === null) {
    return ["ERR NO_SESSION"];
  }
  const record = history.undo(app.session);
  if (record === null) {
    return ["ERR NO_HISTORY"];
  }
  return [
    "UNDO " + record.kind + " score=" + app.session.score +
      " combo=" + app.session.combo + " fuel=" + app.session.fuel,
  ];
}

function doFinish(app, args) {
  if (args.length !== 0) {
    return ["ERR ARG_COUNT"];
  }
  if (app.session === null) {
    return ["ERR NO_SESSION"];
  }
  const car = store.findCar(app.session.car);
  const track = store.findTrack(app.session.track);
  const result = mutations.finishRun(app.session, app.garage, car, track);
  if (result.err !== null) {
    return ["ERR " + result.err];
  }
  app.session = null;
  return [
    "FINISH run=" + result.info.runId + " score=" + result.info.score +
      " drifts=" + result.info.drifts + " combo=" + result.info.maxCombo,
  ];
}

function doDrop(app, args) {
  if (args.length !== 1) {
    return ["ERR ARG_COUNT"];
  }
  const runId = parser.parseInteger(args[0]);
  if (runId === null) {
    return ["ERR ARG_TYPE"];
  }
  const run = app.garage.drop(runId);
  if (run === null) {
    return ["ERR UNKNOWN_RUN"];
  }
  return ["DROP run=" + run.runId + " score=" + run.score];
}

function doState(app, args) {
  if (args.length !== 0) {
    return ["ERR ARG_COUNT"];
  }
  if (app.session === null) {
    return ["STATE none"];
  }
  const track = store.findTrack(app.session.track);
  return [query.formatState(app.session, track)];
}

function doRank(app, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR ARG_COUNT"];
  }
  const limit = parser.parseInteger(args[0]);
  if (limit === null) {
    return ["ERR ARG_TYPE"];
  }
  if (limit < 1 || limit > 1000) {
    return ["ERR K_RANGE"];
  }
  let carId = null;
  if (args.length === 2) {
    const car = store.findCar(args[1]);
    if (car === null) {
      return ["ERR UNKNOWN_CAR"];
    }
    carId = car.id;
  }
  const runs = query.filterRuns(app.garage.runs, carId);
  return ranking.formatRank(ranking.rankRuns(runs, limit));
}

function doStats(app, args) {
  if (args.length !== 0) {
    return ["ERR ARG_COUNT"];
  }
  return [analytics.formatStats(analytics.computeStats(app.garage.runs))];
}

function route(app, cmd, args) {
  if (cmd === "QUIT") {
    return null;
  }
  if (cmd === "INIT") {
    return doInit(app, args);
  }
  if (cmd === "SETUP") {
    return doSetup(app, args);
  }
  if (cmd === "DRIFT") {
    return doDrift(app, args);
  }
  if (cmd === "UNDO") {
    return doUndo(app, args);
  }
  if (cmd === "FINISH") {
    return doFinish(app, args);
  }
  if (cmd === "DROP") {
    return doDrop(app, args);
  }
  if (cmd === "STATE") {
    return doState(app, args);
  }
  if (cmd === "RANK") {
    return doRank(app, args);
  }
  if (cmd === "STATS") {
    return doStats(app, args);
  }
  return ["ERR UNKNOWN_CMD"];
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const app = { session: null, garage: new store.Garage() };
  const out = [];
  for (const raw of input.split("\n")) {
    const tokens = parser.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const lines = route(app, tokens[0], tokens.slice(1));
    if (lines === null) {
      break;
    }
    for (const line of lines) {
      out.push(line);
    }
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
