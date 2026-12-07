"use strict";

const fs = require("fs");

const { tokenize, parseInteger, parseWord } = require("./parser");
const { Squadron, MAX_CREDITS, MAX_FUEL } = require("./store");
const { cmdAdd, cmdUpgrade, cmdMission } = require("./mutations");
const { History, cmdUndo } = require("./history");
const { cmdQuery } = require("./query");
const { cmdRank } = require("./ranking");
const { cmdStats } = require("./analytics");

function cmdInit(sq, args, hist) {
  if (args.length !== 4) {
    return "ERR ARG";
  }
  const name = parseWord(args[1], 20);
  const credits = parseInteger(args[2], 0, MAX_CREDITS);
  const fuel = parseInteger(args[3], 0, MAX_FUEL);
  if (name === null || credits === null || fuel === null) {
    return "ERR ARG";
  }
  hist.clear();
  sq.reset(name, credits, fuel);
  return "OK INIT " + name + " " + credits + " " + fuel;
}

function cmdState(sq) {
  if (!sq.active) {
    return "ERR NO_INIT";
  }
  return "OK STATE " + sq.name + " " + sq.credits + " " + sq.fuel + " " + sq.turn + " " + sq.count() + " " + sq.totalPower();
}

function dispatch(sq, hist, args) {
  const name = args[0].toUpperCase();
  if (name === "INIT") {
    return cmdInit(sq, args, hist);
  } else if (name === "ADD") {
    return cmdAdd(sq, args, hist);
  } else if (name === "UPGRADE") {
    return cmdUpgrade(sq, args, hist);
  } else if (name === "MISSION") {
    return cmdMission(sq, args, hist);
  } else if (name === "UNDO") {
    if (args.length !== 1) {
      return "ERR ARG";
    }
    return cmdUndo(sq, hist);
  } else if (name === "RANK") {
    return cmdRank(sq, args);
  } else if (name === "QUERY") {
    return cmdQuery(sq, args);
  } else if (name === "STATS") {
    if (args.length !== 1) {
      return "ERR ARG";
    }
    return cmdStats(sq);
  } else if (name === "STATE") {
    if (args.length !== 1) {
      return "ERR ARG";
    }
    return cmdState(sq);
  }
  return "ERR CMD";
}

function main() {
  const sq = new Squadron();
  const hist = new History();
  const data = fs.readFileSync(0, "utf8");
  const rows = data.split("\n");
  for (const raw of rows) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    const args = tokenize(line);
    if (args.length === 0) {
      continue;
    }
    if (args[0].toUpperCase() === "QUIT") {
      break;
    }
    const output = dispatch(sq, hist, args);
    if (output !== null && output !== undefined) {
      process.stdout.write(output + "\n");
    }
  }
  return 0;
}

main();
