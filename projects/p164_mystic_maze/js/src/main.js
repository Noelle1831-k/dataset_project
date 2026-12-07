"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const ranking = require("./ranking");
const analytics = require("./analytics");

function cmdUndo(state, hist, args) {
  let count = 1;
  if (args.length > 1) {
    return ["ERR SYNTAX"];
  }
  if (args.length === 1) {
    const value = parser.intArg(args, 0);
    if (value === null) {
      return ["ERR INT"];
    }
    if (value < 1 || value > parser.MAX_HISTORY) {
      return ["ERR RANGE"];
    }
    count = value;
  }
  const applied = history.rollback(hist, state, count);
  if (applied === 0) {
    return ["ERR NOTHING_TO_UNDO"];
  }
  return ["UNDO " + applied + " left=" + hist.length];
}

function dispatch(state, hist, name, args) {
  if (name === "INIT") {
    return mutations.cmdInit(state, hist, args);
  }
  if (name === "SPAWN") {
    return mutations.cmdSpawn(state, hist, args);
  }
  if (name === "MOVE") {
    return mutations.cmdMove(state, hist, args);
  }
  if (name === "FIGHT") {
    return mutations.cmdFight(state, hist, args);
  }
  if (name === "USE") {
    return mutations.cmdUse(state, hist, args);
  }
  if (name === "UNDO") {
    return cmdUndo(state, hist, args);
  }
  if (name === "RANK") {
    return ranking.cmdRank(state, hist, args);
  }
  if (name === "STATS") {
    return analytics.cmdStats(state, hist, args);
  }
  return ["ERR UNKNOWN_CMD"];
}

function run(lines) {
  const state = store.newState();
  const hist = [];
  const output = [];
  for (let i = 0; i < lines.length; i++) {
    const tokens = parser.splitTokens(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    const parsed = parser.parseCommand(tokens);
    if (parsed === null) {
      continue;
    }
    if (parsed.name === "QUIT") {
      break;
    }
    if (parsed.name !== "INIT" && !state.inited) {
      output.push("ERR NOT_INIT");
      continue;
    }
    const produced = dispatch(state, hist, parsed.name, parsed.args);
    for (let k = 0; k < produced.length; k++) {
      output.push(produced[k]);
    }
  }
  return output;
}

function main() {
  let data = "";
  try {
    data = fs.readFileSync(0, "utf8");
  } catch (err) {
    data = "";
  }
  const output = run(data.split(/\r?\n/));
  for (let i = 0; i < output.length; i++) {
    console.log(output[i]);
  }
}

if (require.main === module) {
  main();
}

module.exports = { cmdUndo, dispatch, run };
