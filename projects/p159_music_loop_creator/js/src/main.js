"use strict";

const fs = require("fs");

const { buildStats } = require("./analytics");
const { History } = require("./history");
const { doAdd, doDel, doSet, doTempo } = require("./mutations");
const { parseIntToken, splitLine, validInstrument } = require("./parser");
const { filterTracks } = require("./query");
const { ORDERS, orderTracks } = require("./ranking");
const { Store } = require("./store");

const MAX_UNDO_STEPS = 1000;

function doList(store, args) {
  if (args.length !== 3) {
    return ["ERR ARGS"];
  }
  const instrument = args[0].toLowerCase();
  const minBarsToken = args[1];
  const order = args[2].toLowerCase();
  if (instrument !== "*" && !validInstrument(instrument)) {
    return ["ERR INSTRUMENT"];
  }
  const minBars = parseIntToken(minBarsToken, 0, 1000);
  if (minBars === null) {
    return ["ERR RANGE"];
  }
  if (ORDERS.indexOf(order) < 0) {
    return ["ERR ORDER"];
  }
  let tracks = filterTracks(store, instrument, minBars);
  tracks = orderTracks(tracks, order);
  const lines = [];
  for (const track of tracks) {
    lines.push(`TRACK ${track.id} ${track.instrument} ${track.beats} ` +
      `${track.bars} ${track.gain} ${track.active}`);
  }
  lines.push(`END ${tracks.length}`);
  return lines;
}

function doUndo(store, history, args) {
  if (args.length !== 1) {
    return "ERR ARGS";
  }
  const steps = parseIntToken(args[0], 1, MAX_UNDO_STEPS);
  if (steps === null) {
    return "ERR RANGE";
  }
  const applied = history.undo(steps, store);
  return `OK UNDO ${steps} ${applied}`;
}

function dispatch(store, history, tokens) {
  const command = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (command === "TEMPO") {
    return [doTempo(store, history, args)];
  }
  if (command === "ADD") {
    return [doAdd(store, history, args)];
  }
  if (command === "SET") {
    return [doSet(store, history, args)];
  }
  if (command === "DEL") {
    return [doDel(store, history, args)];
  }
  if (command === "UNDO") {
    return [doUndo(store, history, args)];
  }
  if (command === "LIST") {
    return doList(store, args);
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return ["ERR ARGS"];
    }
    return [buildStats(store)];
  }
  return ["ERR CMD"];
}

function run(text) {
  const store = new Store();
  const history = new History();
  const output = [];
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    const tokens = splitLine(line);
    const command = tokens[0].toUpperCase();
    if (command === "EOF" || command === "QUIT") {
      break;
    }
    for (const item of dispatch(store, history, tokens)) {
      output.push(item);
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

const input = fs.readFileSync(0, "utf8");
run(input);
