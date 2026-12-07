"use strict";

const fs = require("fs");
const { ParseError, parseLine } = require("./lexer");
const { createEngine } = require("./ops");

function dispatch(engine, command, fields) {
  switch (command) {
    case "INIT":
      return engine.opInit(fields);
    case "ROLL":
      return engine.opRoll(fields);
    case "INSPECT":
      return engine.opInspect(fields);
    case "FILTER":
      return engine.opFilter(fields);
    case "LEADERBOARD":
      return engine.opLeaderboard(fields);
    case "UNDO":
      return engine.opUndo(fields);
    case "STATS":
      return engine.opStats(fields);
    default:
      throw new ParseError("UNKNOWN");
  }
}

function handleLine(engine, line) {
  let parsed;
  try {
    parsed = parseLine(line);
  } catch (error) {
    if (error instanceof ParseError) {
      return { text: `ERR ${error.code}`, stop: false };
    }
    throw error;
  }
  if (parsed.command === null) {
    return { text: "", stop: false };
  }
  if (parsed.command === "EXIT" || parsed.command === "QUIT") {
    if (Object.keys(parsed.fields).length > 0) {
      return { text: "ERR ARG", stop: false };
    }
    return { text: "BYE", stop: true };
  }
  try {
    return { text: dispatch(engine, parsed.command, parsed.fields), stop: false };
  } catch (error) {
    if (error instanceof ParseError) {
      return { text: `ERR ${error.code}`, stop: false };
    }
    throw error;
  }
}

function run(input) {
  const engine = createEngine();
  const lines = input.split(/\r?\n/);
  let index = 0;
  while (index < lines.length) {
    const result = handleLine(engine, lines[index]);
    if (result.text) {
      console.log(result.text);
    }
    if (result.stop) {
      break;
    }
    index += 1;
  }
  return 0;
}

if (require.main === module) {
  const source = fs.readFileSync(0, "utf8");
  process.exitCode = run(source);
}

module.exports = { dispatch, handleLine, run };
