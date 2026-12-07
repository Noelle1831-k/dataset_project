"use strict";

// Incremental stdin-to-stdout command loop for Racing Challenge.

const fs = require("fs");

const analytics = require("./analytics");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function handle(garage, tokens) {
  const name = tokens[0];
  if (name === "INIT") {
    return mutations.doInit(garage, tokens);
  }
  if (name === "ADD") {
    return mutations.doAdd(garage, tokens);
  }
  if (name === "TUNE") {
    return mutations.doTune(garage, tokens);
  }
  if (name === "BOOST") {
    return mutations.doBoost(garage, tokens);
  }
  if (name === "RUN") {
    return mutations.doRun(garage, tokens);
  }
  if (name === "DROP") {
    return mutations.doDrop(garage, tokens);
  }
  if (name === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR SYNTAX";
    }
    return history.undo(garage);
  }
  if (name === "QUERY") {
    return query.doQuery(garage, tokens);
  }
  if (name === "RANK") {
    return ranking.doRank(garage, tokens);
  }
  if (name === "STATS") {
    return analytics.doStats(garage, tokens);
  }
  return "ERR UNKNOWN";
}

function runStream(lines, write) {
  const garage = store.newGarage();
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    write(handle(garage, tokens) + "\n");
  }
}

function main() {
  const data = fs.readFileSync(0, "utf8");
  const out = [];
  runStream(data.split("\n"), (line) => {
    out.push(line);
  });
  if (out.length > 0) {
    process.stdout.write(out.join(""));
  }
  return 0;
}

if (require.main === module) {
  process.exit(main());
}

module.exports = { handle, runStream, main };
