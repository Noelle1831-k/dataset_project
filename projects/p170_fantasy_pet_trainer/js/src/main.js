"use strict";

const fs = require("fs");
const { commandName, parseInteger, tokenize } = require("./parser");
const { Game } = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const analytics = require("./analytics");

function dispatch(game, tokens) {
  if (tokens.length === 0) {
    return true;
  }
  const command = commandName(tokens[0]);
  const args = tokens.slice(1);
  if (command === "ADD") {
    console.log(mutations.addPet(game, args));
  } else if (command === "TRAIN") {
    console.log(mutations.trainPet(game, args));
  } else if (command === "CONTEST") {
    console.log(mutations.runContest(game, args));
  } else if (command === "TOURNAMENT") {
    console.log(mutations.runTournament(game, args));
  } else if (command === "QUERY") {
    for (const line of query.runQuery(game, args)) {
      console.log(line);
    }
  } else if (command === "STATS") {
    for (const line of analytics.runStats(game, args)) {
      console.log(line);
    }
  } else if (command === "UNDO") {
    handleUndo(game, args);
  } else if (command === "QUIT") {
    return false;
  } else {
    console.log("ERR SYNTAX");
  }
  return true;
}

function handleUndo(game, args) {
  if (args.length > 1) {
    console.log("ERR SYNTAX");
    return;
  }
  let steps = 1;
  if (args.length === 1) {
    const parsed = parseInteger(args[0], 1, 100);
    if (parsed === null) {
      console.log("ERR ARG");
      return;
    }
    steps = parsed;
  }
  if (history.canUndo(game, steps)) {
    history.undo(game, steps);
    console.log("OK UNDO " + steps);
  } else {
    console.log("ERR NO_HISTORY");
  }
}

function runStream(text) {
  const game = new Game();
  const lines = text.split("\n");
  for (const raw of lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (!dispatch(game, tokens)) {
      break;
    }
  }
  return 0;
}

function main() {
  return runStream(fs.readFileSync(0, "utf8"));
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, handleUndo, runStream };
