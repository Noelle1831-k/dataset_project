"use strict";

// Command router and stdin-to-stdout execution loop.
const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(state, hist, tokens) {
  const command = parser.commandOf(tokens);
  if (command === "ATHLETE") {
    return mutations.createAthlete(state, hist, tokens);
  }
  if (command === "EXERCISE") {
    return mutations.createExercise(state, hist, tokens);
  }
  if (command === "INJURY") {
    return mutations.logInjury(state, hist, tokens);
  }
  if (command === "PROGRESS") {
    return mutations.updateProgress(state, hist, tokens);
  }
  if (command === "ROUTINE") {
    return mutations.planRoutine(state, hist, tokens);
  }
  if (command === "STATUS") {
    return query.statusLine(state, tokens);
  }
  if (command === "LIST") {
    return query.listAthletes(state, tokens);
  }
  if (command === "RANK") {
    return ranking.rankLine(state, tokens);
  }
  if (command === "STATS") {
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    return analytics.statsLine(state);
  }
  if (command === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR ARG";
    }
    const undone = history.undo(state, hist);
    if (undone === null) {
      return "ERR NOHIST";
    }
    return "OK UNDO " + undone;
  }
  return "ERR CMD";
}

function run(text) {
  const state = new store.Store();
  const hist = new history.History();
  const output = [];
  const lines = text.split(/\r?\n/);
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (parser.commandOf(tokens) === "QUIT") {
      if (tokens.length !== 1) {
        output.push("ERR ARG");
        continue;
      }
      break;
    }
    output.push(dispatch(state, hist, tokens));
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

main();
