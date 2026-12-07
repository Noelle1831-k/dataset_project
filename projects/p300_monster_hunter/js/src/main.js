"use strict";

const fs = require("fs");
const parser = require("./parser");
const store = require("./store");
const mutations = require("./mutations");
const history = require("./history");
const query = require("./query");
const ranking = require("./ranking");
const analytics = require("./analytics");

function handleInit(world, tokens) {
  const args = parser.parseArgs(tokens, 1);
  if (args === null) {
    return parser.err("ARGS");
  }
  if (!parser.inRange(args[0], 1, store.MAX_CAPACITY)) {
    return parser.err("RANGE");
  }
  store.resetWorld(world, args[0]);
  return ["OK INIT " + args[0]];
}

function handleUndo(world, tokens) {
  const args = parser.parseArgs(tokens, 1);
  if (args === null) {
    return parser.err("ARGS");
  }
  if (!parser.inRange(args[0], 0, store.MAX_UNDO)) {
    return parser.err("RANGE");
  }
  return history.rollback(world, args[0]);
}

function dispatch(world, tokens) {
  const command = tokens[0];
  if (command === "INIT") {
    return handleInit(world, tokens);
  }
  if (command === "QUIT") {
    return [];
  }
  if (!world.inited) {
    return parser.err("NOINIT");
  }
  switch (command) {
    case "ADD":
      return mutations.handleAdd(world, tokens);
    case "TRACK":
      return mutations.handleTrack(world, tokens);
    case "STRIKE":
      return mutations.handleStrike(world, tokens);
    case "ESCAPE":
      return mutations.handleEscape(world, tokens);
    case "UNDO":
      return handleUndo(world, tokens);
    case "QUERY":
      return query.handleQuery(world, tokens);
    case "RANK":
      return ranking.handleRank(world, tokens);
    case "STATS":
      return analytics.handleStats(world, tokens);
    default:
      return parser.err("UNKNOWN");
  }
}

function runLines(lines) {
  const world = store.createWorld();
  const output = [];
  for (const line of lines) {
    const tokens = parser.tokenize(line);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    const reply = dispatch(world, tokens);
    for (const row of reply) {
      output.push(row);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = runLines(text.split("\n"));
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = main();

module.exports = { dispatch, runLines, handleInit, handleUndo };
