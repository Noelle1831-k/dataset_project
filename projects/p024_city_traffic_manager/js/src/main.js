"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const history = require("./history");
const mutations = require("./mutations");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function dispatch(city, recorder, line) {
  const tokens = parser.tokenize(line);
  if (tokens.length === 0) {
    return [];
  }
  const verb = tokens[0];
  if (verb === "QUIT" || verb === "EOF") {
    return null;
  }
  if (verb === "INIT") {
    return mutations.cmdInit(city, tokens);
  }
  if (!city.initialized) {
    return ["ERR SYNTAX"];
  }
  if (verb === "ADD") {
    return mutations.cmdAdd(city, tokens, recorder);
  }
  if (verb === "DROP") {
    return mutations.cmdDrop(city, tokens, recorder);
  }
  if (verb === "SIGNAL") {
    return mutations.cmdSignal(city, tokens, recorder);
  }
  if (verb === "STEP") {
    return mutations.cmdStep(city, tokens, recorder);
  }
  if (verb === "UNDO") {
    if (tokens.length !== 1) {
      return ["ERR ARG"];
    }
    const kind = recorder.undo(city);
    if (kind === null) {
      return ["ERR UNDO"];
    }
    return ["UNDO " + kind];
  }
  if (verb === "QUERY") {
    return query.cmdQuery(city, tokens);
  }
  if (verb === "RANK") {
    return ranking.cmdRank(city, tokens);
  }
  if (verb === "STATS") {
    return analytics.cmdStats(city, tokens);
  }
  return ["ERR SYNTAX"];
}

function run(text) {
  const city = new store.City();
  const recorder = new history.Recorder();
  const output = [];
  for (const line of text.split("\n")) {
    const reply = dispatch(city, recorder, line);
    if (reply === null) {
      break;
    }
    for (const entry of reply) {
      output.push(entry);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const lines = run(text);
  if (lines.length > 0) {
    process.stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();
