"use strict";

const fs = require("fs");
const { GameError } = require("./domain");
const { ParseError, decodeLine } = require("./lexer");
const { renderReport } = require("./metrics");
const { createEngine } = require("./ops");
const { filterStructures } = require("./search");

const EXITS = ["EXIT", "QUIT"];

function renderError(error) {
  if (error instanceof ParseError) {
    return `ERR ${error.message}`;
  }
  if (error.detail) {
    return `ERR ${error.code} ${error.detail}`;
  }
  return `ERR ${error.code}`;
}

function dispatch(engine, command, args) {
  if (EXITS.includes(command)) {
    for (const key of Object.keys(args)) {
      throw new GameError("ARG", "key=" + key);
    }
    return null;
  }
  if (command === "INIT") {
    return engine.initColony(args);
  }
  if (command === "BUILD") {
    return engine.build(args);
  }
  if (command === "UPGRADE") {
    return engine.upgrade(args);
  }
  if (command === "STEP") {
    return engine.step(args);
  }
  if (command === "ROLLBACK") {
    return engine.rollback(args);
  }
  if (command === "REPORT") {
    for (const key of Object.keys(args)) {
      throw new GameError("ARG", "key=" + key);
    }
    if (engine.getState() === null) {
      throw new GameError("STATE", "init_required");
    }
    return renderReport(engine.getState(), engine.getRegistry(), engine.getJournal());
  }
  if (command === "FILTER") {
    if (engine.getState() === null) {
      throw new GameError("STATE", "init_required");
    }
    return filterStructures(engine.getRegistry().items(), engine.getState().planet, args);
  }
  throw new GameError("COMMAND", "cmd=" + command.toLowerCase());
}

function run() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split("\n")) {
    try {
      const decoded = decodeLine(raw);
      if (decoded === null) {
        continue;
      }
      const lines = dispatch(engine, decoded.command, decoded.args);
      if (lines === null) {
        break;
      }
      for (const line of lines) {
        process.stdout.write(line + "\n");
      }
    } catch (error) {
      if (!(error instanceof ParseError) && !(error instanceof GameError)) {
        throw error;
      }
      process.stdout.write(renderError(error) + "\n");
    }
  }
  return 0;
}

if (require.main === module) {
  run();
}

module.exports = { run, dispatch, renderError };
