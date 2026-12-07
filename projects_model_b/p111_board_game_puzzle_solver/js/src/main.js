"use strict";

const fs = require("fs");
const { InputError, parseLine, rejectArgs } = require("./lexer");
const { createEngine } = require("./ops");

function dispatch(engine, parsed) {
  const command = parsed.command;
  const args = parsed.args;
  if (command === "QUIT" || command === "EXIT") {
    rejectArgs(args);
    return null;
  }
  switch (command) {
    case "INIT":
      return engine.init(args);
    case "ADD":
      return engine.add(args);
    case "PLAY":
      return engine.play(args);
    case "UNDO":
      return engine.undo(args);
    case "EVAL":
      return engine.evaluate(args);
    case "QUERY":
      return engine.query(args);
    case "STATS":
      return engine.stats(args);
    default:
      throw new InputError("UNKNOWN_CMD");
  }
}

function runCli(input) {
  const output = [];
  const engine = createEngine();
  const rawLines = input.split(/\r?\n/);
  let stopped = false;
  for (const raw of rawLines) {
    if (stopped) {
      break;
    }
    try {
      const parsed = parseLine(raw);
      if (parsed === undefined) {
        continue;
      }
      const lines = dispatch(engine, parsed);
      if (lines === null) {
        stopped = true;
        break;
      }
      for (const line of lines) {
        output.push(line);
      }
    } catch (error) {
      output.push(error instanceof InputError
        ? `ERR ${error.code}` : "ERR SYNTAX");
    }
  }
  return output.length ? `${output.join("\n")}\n` : "";
}

const input = fs.readFileSync(0, "utf8");
process.stdout.write(runCli(input));
