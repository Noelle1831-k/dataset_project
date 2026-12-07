"use strict";

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

const MUTATING = ["INIT", "CAR", "RACE", "NITRO", "STEP"];

const HANDLERS = {
  INIT: mutations.doInit,
  CAR: mutations.doCar,
  RACE: mutations.doRace,
  STEP: mutations.doStep,
  NITRO: mutations.doNitro,
  STATE: query.doState,
  RANK: ranking.doRank,
  STATS: analytics.doStats,
};

function handleUndo(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const label = history.undoLast(state);
  if (label === null) {
    return ["ERR NO_UNDO"];
  }
  return ["OK UNDO " + label];
}

function dispatch(state, tokens) {
  const cmd = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (cmd === "UNDO") {
    return handleUndo(state, args);
  }
  const handler = HANDLERS[cmd];
  if (!handler) {
    return ["ERR UNKNOWN"];
  }
  if (MUTATING.indexOf(cmd) >= 0) {
    history.pushSnapshot(state, cmd);
    const result = handler(state, args);
    if (result.length > 0 && result[0].startsWith("ERR")) {
      history.dropSnapshot(state);
    }
    return result;
  }
  return handler(state, args);
}

function run(text) {
  const state = store.newState();
  const out = [];
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const line = lines[i].trim();
    if (line.length === 0) {
      continue;
    }
    const tokens = parser.splitTokens(line);
    if (tokens[0].toUpperCase() === "QUIT") {
      break;
    }
    const result = dispatch(state, tokens);
    for (let j = 0; j < result.length; j += 1) {
      out.push(result[j]);
    }
  }
  return out;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const out = run(text);
  if (out.length > 0) {
    process.stdout.write(out.join("\n") + "\n");
  }
}

main();
