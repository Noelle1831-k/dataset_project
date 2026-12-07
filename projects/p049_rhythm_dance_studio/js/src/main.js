"use strict";
// stdin-to-stdout protocol loop and command dispatcher.
const fs = require("fs");
const { parseInteger, tokenize } = require("./parser");
const { newState } = require("./store");
const { hire, openClass, book, runClass } = require("./mutations");
const { clearHistory, undo } = require("./history");
const { handleQuery } = require("./query");

function dispatch(state, tokens) {
  const command = tokens[0];
  const args = tokens.slice(1);
  if (command === "INIT") {
    if (args.length !== 1) {
      return { state: state, lines: ["ERR SYNTAX"] };
    }
    const cash = parseInteger(args[0], 0, 1000000000);
    if (cash === null) {
      return { state: state, lines: ["ERR RANGE"] };
    }
    clearHistory();
    return { state: newState(cash), lines: ["OK INIT " + String(cash)] };
  }
  if (command === "HIRE") {
    return { state: state, lines: [hire(state, args)] };
  }
  if (command === "OPEN") {
    return { state: state, lines: [openClass(state, args)] };
  }
  if (command === "BOOK") {
    return { state: state, lines: [book(state, args)] };
  }
  if (command === "RUN") {
    return { state: state, lines: [runClass(state, args)] };
  }
  if (command === "UNDO") {
    if (args.length !== 0) {
      return { state: state, lines: ["ERR SYNTAX"] };
    }
    const restored = undo();
    if (restored === null) {
      return { state: state, lines: ["ERR NO_HISTORY"] };
    }
    return { state: restored.state, lines: [restored.message] };
  }
  if (command === "QUERY") {
    return { state: state, lines: handleQuery(state, args) };
  }
  return { state: state, lines: ["ERR UNKNOWN"] };
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  let state = newState(0);
  for (const raw of input.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    if (tokens[0] === "QUIT") {
      break;
    }
    let result;
    try {
      result = dispatch(state, tokens);
    } catch (error) {
      result = { state: state, lines: ["ERR INTERNAL"] };
    }
    state = result.state;
    for (const line of result.lines) {
      console.log(line);
    }
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, main };
