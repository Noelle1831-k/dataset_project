"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(garage, timeline, verb, args) {
  let outcome = null;
  if (verb === "CAR") {
    outcome = mutations.cmdCar(garage, args);
  } else if (verb === "UPGRADE") {
    outcome = mutations.cmdUpgrade(garage, args);
  } else if (verb === "RACE") {
    outcome = mutations.cmdRace(garage, args);
  } else if (verb === "FEAT") {
    outcome = mutations.cmdFeat(garage, args);
  } else if (verb === "UNDO") {
    if (args.length !== 0) {
      return "ERR BAD_ARG";
    }
    const action = timeline.undo(garage);
    if (action === null) {
      return "ERR NO_UNDO";
    }
    return "OK UNDO " + action;
  } else if (verb === "LIST") {
    return query.cmdList(garage, args);
  } else if (verb === "RANK") {
    return ranking.cmdRank(garage, args);
  } else if (verb === "STATS") {
    return analytics.cmdStats(garage, args);
  } else {
    return "ERR BAD_CMD";
  }
  timeline.push(outcome[1]);
  return outcome[0];
}

function run(text, emit) {
  const garage = new store.Garage();
  const timeline = new history.Timeline();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const parsed = parser.parseCommand(lines[i]);
    const verb = parsed[0];
    const args = parsed[1];
    if (verb === null || verb === undefined) {
      continue;
    }
    if (verb === "QUIT") {
      break;
    }
    const block = dispatch(garage, timeline, verb, args);
    emit(block);
  }
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  run(data, (block) => console.log(block));
}

main();
