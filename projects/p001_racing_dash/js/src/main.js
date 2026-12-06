"use strict";

const fs = require("fs");

const { DashError, tokenize, needArgs } = require("./parser");
const { World } = require("./store");
const { cmdInit, cmdAddCar, cmdStep, cmdTraffic, cmdBoost } = require("./mutations");
const { undo } = require("./history");
const { cmdState, cmdStandings } = require("./query");
const { cmdStats } = require("./analytics");

function cmdUndo(world, args) {
  needArgs(args, 0);
  const label = undo(world);
  return "OK UNDO " + label;
}

const handlers = {
  INIT: cmdInit,
  ADD_CAR: cmdAddCar,
  STEP: cmdStep,
  TRAFFIC: cmdTraffic,
  BOOST: cmdBoost,
  UNDO: cmdUndo,
  STANDINGS: cmdStandings,
  STATE: cmdState,
  STATS: cmdStats,
};

function dispatch(world, args) {
  const name = args[0].toUpperCase();
  const handler = handlers[name];
  if (handler === undefined) {
    return "ERR UNKNOWN";
  }
  try {
    return handler(world, args.slice(1));
  } catch (err) {
    if (err instanceof DashError) {
      return err.code;
    }
    return "ERR UNKNOWN";
  }
}

function run(text, emit) {
  const world = new World();
  const lines = text.split(/\r?\n/);
  for (const raw of lines) {
    const args = tokenize(raw);
    if (args.length === 0) {
      continue;
    }
    if (args[0].toUpperCase() === "QUIT") {
      break;
    }
    const text2 = dispatch(world, args);
    if (text2) {
      emit(text2);
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const chunks = [];
  run(input, (line) => chunks.push(line));
  if (chunks.length > 0) {
    process.stdout.write(chunks.join("\n") + "\n");
  }
}

if (require.main === module) {
  main();
}

module.exports = { handlers, dispatch, run };
