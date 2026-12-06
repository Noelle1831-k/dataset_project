"use strict";

const fs = require("fs");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const storeModule = require("./store");

function undoLine(state) {
  const kind = history.undo(state);
  if (kind === null) {
    return "ERR NO_HISTORY";
  }
  state.undos += 1;
  const label = kind === "P" ? "PLACE" : (kind === "R" ? "ROTATE" : "STEP");
  return "OK UNDO " + label + " moves=" + state.moves + " arrows=" +
    state.arrowCount + " pos=" + (state.pos[0] + 1) + "," + (state.pos[1] + 1);
}

function dispatch(state, command, args) {
  if (command === "QUIT") {
    if (args.length !== 0) {
      return { output: "ERR BAD_ARGS", stop: false };
    }
    return { output: null, stop: true };
  }
  state.commands += 1;
  if (command === "INIT") {
    return { output: mutations.doInit(state, args), stop: false };
  }
  if (!state.active) {
    return { output: "ERR NO_INIT", stop: false };
  }
  if (command === "PLACE") {
    return { output: mutations.doPlace(state, args), stop: false };
  }
  if (command === "ROTATE") {
    return { output: mutations.doRotate(state, args), stop: false };
  }
  if (command === "STEP") {
    return { output: mutations.doStep(state, args), stop: false };
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return { output: "ERR BAD_ARGS", stop: false };
    }
    return { output: undoLine(state), stop: false };
  }
  if (command === "EVAL") {
    if (args.length !== 0) {
      return { output: "ERR BAD_ARGS", stop: false };
    }
    return { output: analytics.evalLine(state), stop: false };
  }
  if (command === "STATS") {
    if (args.length !== 0) {
      return { output: "ERR BAD_ARGS", stop: false };
    }
    return { output: analytics.statsLine(state), stop: false };
  }
  return { output: "ERR UNKNOWN", stop: false };
}

function main() {
  const state = new storeModule.State();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = parser.splitTokens(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    const result = dispatch(state, tokens[0], tokens.slice(1));
    if (result.stop) {
      break;
    }
    if (result.output.startsWith("ERR")) {
      state.errors += 1;
    } else {
      state.valid += 1;
    }
    console.log(result.output);
  }
}

main();
