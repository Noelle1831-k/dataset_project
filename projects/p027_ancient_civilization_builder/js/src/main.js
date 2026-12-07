const fs = require("fs");

const { tokenizeLine, parseUint } = require("./parser");
const { newState, resetState } = require("./store");
const { dispatchMutation } = require("./mutations");
const { undo } = require("./history");
const { listLines } = require("./query");
const { topK } = require("./ranking");
const { statsLines } = require("./analytics");

function handleInit(state, tokens) {
  const values = [];
  for (let index = 1; index <= 3; index += 1) {
    if (index >= tokens.length) {
      return "ERR BAD_ARGS";
    }
    const value = parseUint(tokens[index], 0, 1000000);
    if (value === null) {
      return "ERR BAD_NUM";
    }
    values.push(value);
  }
  if (tokens.length !== 4) {
    return "ERR BAD_ARGS";
  }
  resetState(state, values[0], values[1], values[2]);
  return "OK INIT";
}

function handleList(state, tokens) {
  let includeAll = false;
  if (tokens.length > 1) {
    if (tokens.length === 2 && tokens[1].toUpperCase() === "ALL") {
      includeAll = true;
    } else {
      return "ERR BAD_ARGS";
    }
  }
  const lines = listLines(state, includeAll);
  for (let i = 0; i < lines.length; i += 1) {
    console.log(lines[i]);
  }
  return null;
}

function handleRank(state, tokens) {
  if (tokens.length !== 2) {
    return "ERR BAD_ARGS";
  }
  const k = parseUint(tokens[1], 1, 100);
  if (k === null) {
    return "ERR BAD_NUM";
  }
  const lines = topK(state, k);
  for (let i = 0; i < lines.length; i += 1) {
    console.log(lines[i]);
  }
  return null;
}

function handle(state, line) {
  const tokens = tokenizeLine(line);
  if (tokens.length === 0) {
    return null;
  }
  const verb = tokens[0].toUpperCase();
  if (verb === "QUIT") {
    return "QUIT";
  }
  if (verb === "INIT") {
    return handleInit(state, tokens);
  }
  if (!state.init) {
    return "ERR NO_INIT";
  }
  if (verb === "BUILD" || verb === "UPGRADE" || verb === "RAZE" || verb === "STEP") {
    let expected = 2;
    if (verb === "BUILD") {
      expected = 3;
    }
    if (tokens.length !== expected) {
      return "ERR BAD_ARGS";
    }
    return dispatchMutation(state, verb, tokens);
  }
  if (verb === "UNDO") {
    if (tokens.length !== 1) {
      return "ERR BAD_ARGS";
    }
    return undo(state);
  }
  if (verb === "LIST") {
    return handleList(state, tokens);
  }
  if (verb === "RANK") {
    return handleRank(state, tokens);
  }
  if (verb === "STATS") {
    if (tokens.length !== 1) {
      return "ERR BAD_ARGS";
    }
    const lines = statsLines(state);
    for (let i = 0; i < lines.length; i += 1) {
      console.log(lines[i]);
    }
    return null;
  }
  return "ERR UNKNOWN";
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const state = newState();
  const lines = text.split("\n");
  for (let i = 0; i < lines.length; i += 1) {
    const result = handle(state, lines[i]);
    if (result === "QUIT") {
      break;
    }
    if (result !== null) {
      console.log(result);
    }
  }
}

run();
