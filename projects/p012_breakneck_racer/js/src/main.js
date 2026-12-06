"use strict";

const fs = require("fs");
const parser = require("./parser");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const analytics = require("./analytics");
const { Store } = require("./store");

class Engine {
  constructor() {
    this.store = new Store();
    this.history = new history.History();
  }

  snapshot() {
    return history.snapshot(this.store);
  }

  doInit(tokens) {
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    const cap = parser.toInt(tokens[0]);
    if (cap === null) {
      return "ERR ARG";
    }
    if (cap < 8 || cap > 512) {
      return "ERR RANGE";
    }
    this.store.reset(cap);
    this.history.clear();
    return "OK INIT";
  }

  doCar(tokens) {
    if (tokens.length !== 6) {
      return "ERR ARG";
    }
    if (!parser.isIdent(tokens[0])) {
      return "ERR ID";
    }
    const [car, err] = mutations.buildCar(tokens);
    if (err !== null) {
      return `ERR ${err}`;
    }
    this.history.push(this.snapshot());
    if (!this.store.putCar(car)) {
      this.history.undo(this.store, 1);
      return "ERR CAP";
    }
    return `OK CAR ${car.cid}`;
  }

  doTrack(tokens) {
    if (tokens.length !== 4) {
      return "ERR ARG";
    }
    if (!parser.isIdent(tokens[0])) {
      return "ERR ID";
    }
    const [track, err] = mutations.buildTrack(tokens);
    if (err !== null) {
      return `ERR ${err}`;
    }
    this.history.push(this.snapshot());
    if (!this.store.putTrack(track)) {
      this.history.undo(this.store, 1);
      return "ERR CAP";
    }
    return `OK TRACK ${track.tid}`;
  }

  doRace(tokens) {
    if (tokens.length < 4) {
      return "ERR ARG";
    }
    if (!parser.isIdent(tokens[0])) {
      return "ERR ID";
    }
    const [race, err] = mutations.buildRace(this.store, tokens);
    if (err !== null) {
      return `ERR ${err}`;
    }
    this.history.push(this.snapshot());
    if (!this.store.putRace(race)) {
      this.history.undo(this.store, 1);
      return "ERR CAP";
    }
    return `OK RACE ${race.rid} ${race.cars.length}`;
  }

  doTick(tokens) {
    if (tokens.length !== 2) {
      return "ERR ARG";
    }
    const race = this.store.races[tokens[0]];
    if (race === undefined) {
      return "ERR NOENT";
    }
    const steps = parser.toInt(tokens[1]);
    if (steps === null) {
      return "ERR ARG";
    }
    if (steps < 1 || steps > 50) {
      return "ERR RANGE";
    }
    this.history.push(this.snapshot());
    const leader = mutations.advance(this.store, race, steps);
    return `OK TICK ${race.rid} ${race.tick} ${leader.cid} ${leader.progress}`;
  }

  doUndo(tokens) {
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    const want = parser.toInt(tokens[0]);
    if (want === null) {
      return "ERR ARG";
    }
    if (want < 1 || want > 32) {
      return "ERR RANGE";
    }
    if (this.history.depth() === 0) {
      return "ERR STATE";
    }
    const done = this.history.undo(this.store, want);
    return `OK UNDO ${done}`;
  }

  doStats(tokens) {
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    const race = this.store.races[tokens[0]];
    if (race === undefined) {
      return "ERR NOENT";
    }
    return analytics.statsLine(race);
  }

  dispatch(line) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      return null;
    }
    const [name, payload] = parser.parseCommand(tokens);
    if (name === "QUIT") {
      return "__EXIT__";
    }
    if (name === "INIT") {
      return this.doInit(payload);
    }
    if (!this.store.initialized) {
      return "ERR STATE";
    }
    if (name === "CAR") {
      return this.doCar(payload);
    }
    if (name === "TRACK") {
      return this.doTrack(payload);
    }
    if (name === "RACE") {
      return this.doRace(payload);
    }
    if (name === "TICK") {
      return this.doTick(payload);
    }
    if (name === "UNDO") {
      return this.doUndo(payload);
    }
    if (name === "QUERY") {
      return query.handleQuery(this.store, payload);
    }
    if (name === "STATS") {
      return this.doStats(payload);
    }
    return "ERR ARG";
  }
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const lines = text.split("\n");
  const engine = new Engine();
  const out = [];
  for (const line of lines) {
    const result = engine.dispatch(line);
    if (result === null) {
      continue;
    }
    if (result === "__EXIT__") {
      break;
    }
    out.push(result);
  }
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = run();

module.exports = { Engine, run };
