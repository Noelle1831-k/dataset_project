"use strict";

const fs = require("fs");
const history = require("./history");
const mutations = require("./mutations");
const parser = require("./parser");
const query = require("./query");
const ranking = require("./ranking");
const store = require("./store");

function dispatch(world, tokens) {
  const command = tokens[0];
  if (command === "INIT") {
    if (tokens.length !== 1) {
      return ["ERR ARGS"];
    }
    store.clearWorld(world);
    history.clearHistory();
    return ["INIT"];
  }
  let result;
  if (command === "ADD") {
    result = mutations.addCommand(world, tokens);
  } else if (command === "BUILD") {
    result = mutations.buildCommand(world, tokens);
  } else if (command === "RAID") {
    result = mutations.raidCommand(world, tokens);
  } else if (command === "UNDO") {
    result = history.undoCommand(world, tokens);
  } else if (command === "QUERY") {
    return query.queryCommand(world, tokens).lines;
  } else if (command === "RANK") {
    return ranking.rankCommand(world, tokens).lines;
  } else {
    return ["ERR CMD"];
  }
  if (result.ok) {
    return [result.data];
  }
  return [`ERR ${result.data}`];
}

function runStream(text) {
  const world = store.newWorld();
  const lines = text.split(/\r?\n/);
  for (let i = 0; i < lines.length; i += 1) {
    const tokens = parser.tokenize(lines[i]);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      if (tokens.length === 1) {
        break;
      }
      console.log("ERR ARGS");
      continue;
    }
    const output = dispatch(world, tokens);
    for (let j = 0; j < output.length; j += 1) {
      console.log(output[j]);
    }
  }
  return 0;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  return runStream(text);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, runStream, main };
