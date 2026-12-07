"use strict";

const fs = require("fs");

const { statsLine } = require("./analytics");
const { logLines, undo } = require("./history");
const { HANDLERS } = require("./mutations");
const { parseBounded, tokenize } = require("./parser");
const { listLines, showLines } = require("./query");
const { rankLines } = require("./ranking");
const { CAPACITY, MAX_BUDGET, makeState, resetState } = require("./store");

function handleInit(state, args) {
  if (args.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const budget = parseBounded(args[0], 0, MAX_BUDGET);
  if (budget === null) {
    return ["ERR RANGE"];
  }
  resetState(state, budget);
  return [`OK INIT budget=${budget}`];
}

function handleTop(state, rest) {
  if (rest.length !== 1) {
    return ["ERR SYNTAX"];
  }
  const limit = parseBounded(rest[0], 1, CAPACITY);
  if (limit === null) {
    return ["ERR RANGE"];
  }
  return rankLines(state, limit);
}

function handleState(state, args) {
  if (args.length < 1) {
    return ["ERR SYNTAX"];
  }
  const sub = args[0];
  const rest = args.slice(1);
  if (sub === "LIST") {
    return listLines(state, rest);
  }
  if (sub === "SHOW") {
    return showLines(state, rest);
  }
  if (sub === "STATS") {
    return rest.length === 0 ? [statsLine(state)] : ["ERR SYNTAX"];
  }
  if (sub === "HISTORY") {
    return rest.length === 0 ? logLines(state) : ["ERR SYNTAX"];
  }
  if (sub === "TOP") {
    return handleTop(state, rest);
  }
  return ["ERR SYNTAX"];
}

function handleUndo(state, args) {
  if (args.length !== 0) {
    return ["ERR SYNTAX"];
  }
  const replayed = undo(state);
  if (replayed === null) {
    return ["ERR UNDO"];
  }
  return [`OK UNDO ${replayed[0]} ${replayed[1]}`];
}

function dispatch(state, tokens) {
  const cmd = tokens[0];
  const args = tokens.slice(1);
  if (cmd === "INIT") {
    return handleInit(state, args);
  }
  if (cmd === "STATE") {
    return handleState(state, args);
  }
  if (cmd === "UNDO") {
    return handleUndo(state, args);
  }
  const handler = HANDLERS[cmd];
  if (handler === undefined) {
    return ["ERR SYNTAX"];
  }
  return handler(state, args);
}

function run(text) {
  const state = makeState();
  const output = [];
  const raw_lines = text.split(/\r?\n/);
  for (const raw of raw_lines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    for (const line of dispatch(state, tokens)) {
      output.push(line);
    }
  }
  return output;
}

function main() {
  const text = fs.readFileSync(0, "utf8");
  const output = run(text);
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handleInit, handleState, handleUndo, dispatch, run };
