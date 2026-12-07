"use strict";

const fs = require("fs");
const { createHistory } = require("./history");
const { deploy, engage, move } = require("./mutations");
const { commandArgs, commandName, parseBounded, tokenize } = require("./parser");
const { handleQuery } = require("./query");
const { createState } = require("./store");

const KNOWN = new Set(["INIT", "DEPLOY", "MOVE", "ENGAGE", "UNDO", "QUERY", "QUIT"]);

function runInput(text) {
  let state = null;
  let history = createHistory();
  const lines = text.split(/\r?\n/);
  for (const rawLine of lines) {
    const tokens = tokenize(rawLine);
    if (tokens.length === 0) {
      continue;
    }
    const name = commandName(tokens);
    const args = commandArgs(tokens);
    if (name === "QUIT") {
      console.log("BYE");
      return 0;
    }
    if (!KNOWN.has(name)) {
      console.log("ERR BAD_SYNTAX");
      continue;
    }
    if (name === "INIT") {
      if (args.length !== 1) {
        console.log("ERR BAD_ARG");
        continue;
      }
      const planets = parseBounded(args[0], 1, 16);
      if (planets === null) {
        console.log("ERR BAD_ARG");
        continue;
      }
      state = createState(planets);
      history = createHistory();
      console.log("OK INIT " + planets + " " + state.capacity());
      continue;
    }
    if (state === null) {
      console.log("ERR STATE");
      continue;
    }
    if (name === "DEPLOY") {
      console.log(deploy(state, history, args));
    } else if (name === "MOVE") {
      console.log(move(state, history, args));
    } else if (name === "ENGAGE") {
      console.log(engage(state, history, args));
    } else if (name === "UNDO") {
      if (args.length !== 1) {
        console.log("ERR BAD_ARG");
        continue;
      }
      const steps = parseBounded(args[0], 1, 1000);
      if (steps === null) {
        console.log("ERR BAD_ARG");
        continue;
      }
      const restored = history.undo(steps);
      if (restored === null) {
        console.log("ERR NO_HISTORY");
        continue;
      }
      state = restored;
      console.log("OK UNDO " + steps);
    } else if (name === "QUERY") {
      console.log(handleQuery(state, args));
    }
  }
  return 0;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = runInput(input);
}

module.exports = { runInput };
