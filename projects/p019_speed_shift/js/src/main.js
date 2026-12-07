"use strict";

const fs = require("fs");

const parser = require("./parser");
const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(engine, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "CAR") {
    return mutations.carCommand(engine, tokens);
  }
  if (command === "TRACK") {
    return mutations.trackCommand(engine, tokens);
  }
  if (command === "RUN") {
    return mutations.runCommand(engine, tokens);
  }
  if (command === "UNDO") {
    return history.undoCommand(engine, tokens);
  }
  if (command === "TOP") {
    return ranking.topCommand(engine, tokens);
  }
  if (command === "LIST") {
    return query.listCommand(engine, tokens);
  }
  if (command === "STATS") {
    return analytics.statsCommand(engine, tokens);
  }
  if (command === "STATE") {
    return analytics.stateCommand(engine, tokens);
  }
  if (command === "QUIT") {
    if (tokens.length > 1) {
      throw new parser.CliError("EXTRA_ARGS");
    }
    return null;
  }
  throw new parser.CliError("UNKNOWN");
}

function main() {
  const engine = store.newEngine();
  const payload = fs.readFileSync(0, "utf8");
  const rows = payload.split("\n");
  for (let i = 0; i < rows.length; i += 1) {
    const tokens = parser.splitLine(rows[i]);
    if (tokens.length === 0) {
      continue;
    }
    let output;
    try {
      output = dispatch(engine, tokens);
    } catch (err) {
      if (err instanceof parser.CliError) {
        process.stdout.write("ERR " + err.code + "\n");
        continue;
      }
      throw err;
    }
    if (output === null) {
      break;
    }
    for (let j = 0; j < output.length; j += 1) {
      process.stdout.write(output[j] + "\n");
    }
  }
  return 0;
}

const status = main();
process.exit(status);
