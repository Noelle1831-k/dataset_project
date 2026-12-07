"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const FIELD_BOUNDS = mutations.FIELD_BOUNDS;

function bounded(text, low, high) {
  const value = parser.parseInteger(text);
  if (value === null) {
    return { value: null, error: "ERR ARGS" };
  }
  if (value < low || value > high) {
    return { value: null, error: "ERR RANGE" };
  }
  return { value: value, error: null };
}

function cmdAdd(state, hist, args) {
  if (args.length !== 5) {
    return ["ERR ARGS"];
  }
  const cid = args[0];
  const name = args[1];
  if (!parser.validToken(cid, parser.ID_LIMIT) || !parser.validToken(name, parser.NAME_LIMIT)) {
    return ["ERR ARGS"];
  }
  const values = [];
  const spec = [[2, 50, 400], [3, 10, 100], [4, 1, 100]];
  for (let i = 0; i < spec.length; i += 1) {
    const part = bounded(args[spec[i][0]], spec[i][1], spec[i][2]);
    if (part.error !== null) {
      return [part.error];
    }
    values.push(part.value);
  }
  if (store.findCar(state, cid) !== null) {
    return ["ERR DUP_ID"];
  }
  history.push(hist, state);
  const err = mutations.addCar(state, cid, name, values[0], values[1], values[2]);
  if (err !== null) {
    return ["ERR " + err];
  }
  return ["OK ADD " + cid];
}

function cmdUpd(state, hist, args) {
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const cid = args[0];
  const field = args[1];
  if (!parser.validToken(cid, parser.ID_LIMIT)) {
    return ["ERR ARGS"];
  }
  if (FIELD_BOUNDS[field] === undefined) {
    return ["ERR BAD_FIELD"];
  }
  const low = FIELD_BOUNDS[field][0];
  const high = FIELD_BOUNDS[field][1];
  const part = bounded(args[2], low, high);
  if (part.error !== null) {
    return [part.error];
  }
  if (store.findCar(state, cid) === null) {
    return ["ERR NOT_FOUND"];
  }
  history.push(hist, state);
  mutations.updateCar(state, cid, field, part.value);
  return ["OK UPD " + cid + " " + field + " " + String(part.value)];
}

function cmdDel(state, hist, args) {
  if (args.length !== 1) {
    return ["ERR ARGS"];
  }
  const cid = args[0];
  if (!parser.validToken(cid, parser.ID_LIMIT)) {
    return ["ERR ARGS"];
  }
  if (store.findCar(state, cid) === null) {
    return ["ERR NOT_FOUND"];
  }
  history.push(hist, state);
  mutations.deleteCar(state, cid);
  return ["OK DEL " + cid];
}

function cmdRace(state, hist, args) {
  if (args.length !== 2) {
    return ["ERR ARGS"];
  }
  const track = parser.parseTrack(args[0]);
  if (track === null || !parser.validToken(args[1], parser.ID_LIMIT)) {
    return ["ERR ARGS"];
  }
  const car = store.findCar(state, args[1]);
  if (car === null) {
    return ["ERR NOT_FOUND"];
  }
  if (state.results.length >= store.MAX_RESULTS) {
    return ["ERR FULL"];
  }
  history.push(hist, state);
  const total = mutations.recordRace(state, track, car);
  if (total === null) {
    return ["ERR FULL"];
  }
  return ["OK RACE " + track + " " + car.id + " " + String(total)];
}

function cmdRank(state, hist, args) {
  if (args.length < 1 || args.length > 2) {
    return ["ERR ARGS"];
  }
  const track = parser.parseTrack(args[0]);
  if (track === null) {
    return ["ERR ARGS"];
  }
  let limit = ranking.DEFAULT_LIMIT;
  if (args.length === 2) {
    const part = bounded(args[1], 1, ranking.MAX_LIMIT);
    if (part.error !== null) {
      return [part.error];
    }
    limit = ranking.clampLimit(part.value);
  }
  const rows = ranking.rankTrack(state, track, limit);
  const lines = ["RANK " + track + " " + String(rows.length)];
  for (let i = 0; i < rows.length; i += 1) {
    lines.push(String(i + 1) + " " + rows[i].car + " " + String(rows[i].ms));
  }
  return lines;
}

function cmdList(state, hist, args) {
  if (args.length > 1) {
    return ["ERR ARGS"];
  }
  let minSpeed = 0;
  if (args.length === 1) {
    minSpeed = parser.parseInteger(args[0]);
    if (minSpeed === null) {
      return ["ERR ARGS"];
    }
  }
  const cars = query.listCars(state, minSpeed);
  const lines = ["LIST " + String(cars.length)];
  for (let i = 0; i < cars.length; i += 1) {
    const car = cars[i];
    lines.push(car.id + " " + car.name + " " + String(car.speed) + " " +
      String(car.grip) + " " + String(car.reliability));
  }
  return lines;
}

function dispatch(state, hist, line) {
  const parts = parser.tokenize(line);
  if (parts.length === 0) {
    return [];
  }
  const cmd = parts[0].toUpperCase();
  const args = parts.slice(1);
  if (cmd === "ADD") {
    return cmdAdd(state, hist, args);
  }
  if (cmd === "UPD") {
    return cmdUpd(state, hist, args);
  }
  if (cmd === "DEL") {
    return cmdDel(state, hist, args);
  }
  if (cmd === "RACE") {
    return cmdRace(state, hist, args);
  }
  if (cmd === "RANK") {
    return cmdRank(state, hist, args);
  }
  if (cmd === "LIST") {
    return cmdList(state, hist, args);
  }
  if (cmd === "STATS") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    return [analytics.formatStats(analytics.stats(state))];
  }
  if (cmd === "UNDO") {
    if (args.length > 0) {
      return ["ERR ARGS"];
    }
    if (!history.rewind(hist, state)) {
      return ["ERR EMPTY"];
    }
    return ["OK UNDO"];
  }
  return ["ERR INVALID_CMD"];
}

function main() {
  const state = store.newState();
  const hist = [];
  const data = fs.readFileSync(0, "utf8");
  const lines = data.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line === "") {
      continue;
    }
    if (line.toUpperCase() === "QUIT") {
      break;
    }
    const out = dispatch(state, hist, line);
    for (let j = 0; j < out.length; j += 1) {
      console.log(out[j]);
    }
  }
}

main();
