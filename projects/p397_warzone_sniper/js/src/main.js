"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const analytics = require("./analytics");

function route(command, args, state, snapshots) {
  if (command === "INIT") {
    return mutations.commandInit(args, state, snapshots);
  }
  if (command === "ADD") {
    return mutations.commandAdd(args, state, snapshots);
  }
  if (command === "UPDATE") {
    return mutations.commandUpdate(args, state, snapshots);
  }
  if (command === "SHOT") {
    return mutations.commandShot(args, state, snapshots);
  }
  if (command === "UNDO") {
    if (args.length !== 1) {
      return ["ERR ARGS"];
    }
    const steps = parser.parseInteger(args[0]);
    if (steps === null) {
      return ["ERR ARGS"];
    }
    if (steps < 1) {
      return ["ERR RANGE"];
    }
    if (!history.restore(snapshots, state, steps)) {
      return ["ERR HISTORY"];
    }
    return [`OK UNDO ${steps} score=${state.score} ammo=${state.ammo} alert=${state.alert} failed=${state.failed}`];
  }
  if (command === "QUERY") {
    return query.commandQuery(args, state);
  }
  if (command === "STATS") {
    return analytics.commandStats(args, state, snapshots);
  }
  return ["ERR CMD"];
}

function run(text) {
  const state = store.createState();
  const snapshots = [];
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const parsed = parser.parseCommand(line);
    if (parsed.command === null) {
      continue;
    }
    if (parsed.command === "QUIT") {
      break;
    }
    const output = route(parsed.command, parsed.args, state, snapshots);
    for (const item of output) {
      console.log(item);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return run(text);
}

if (require.main === module) {
  main();
}

module.exports = { route, run };
