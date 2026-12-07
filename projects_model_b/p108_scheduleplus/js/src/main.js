"use strict";

const fs = require("fs");

const { decodeFrame, parsePairs } = require("./lexer");
const { DomainError } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { ADD_KEYS, UPDATE_KEYS, createOperations } = require("./ops");
const { applyFilter, buildPlan } = require("./search");
const { evaluateMetrics } = require("./metrics");

const FILTER_KEYS = new Set(["key", "op", "val"]);
const ROLLBACK_KEYS = new Set(["n"]);
const SINGLE_ID = new Set(["id"]);
const STOP_COMMANDS = ["EXIT", "QUIT"];

function dispatch(engine, command, tokens) {
  switch (command) {
    case "ADD":
      return engine.add(parsePairs(tokens, ADD_KEYS));
    case "UPDATE":
      return engine.update(parsePairs(tokens, UPDATE_KEYS));
    case "REMOVE":
      return engine.remove(parsePairs(tokens, SINGLE_ID));
    case "INSPECT":
      return engine.inspect(parsePairs(tokens, SINGLE_ID));
    case "ROLLBACK":
      return engine.rollback(parsePairs(tokens, ROLLBACK_KEYS));
    case "FILTER":
      return applyFilter(engine.registry, parsePairs(tokens, FILTER_KEYS));
    case "PLAN":
      if (tokens.length > 0) {
        throw new DomainError("SYNTAX");
      }
      return buildPlan(engine.registry);
    case "REPORT":
      if (tokens.length > 0) {
        throw new DomainError("SYNTAX");
      }
      return evaluateMetrics(engine.registry);
    default:
      throw new DomainError("UNKNOWN_CMD");
  }
}

function run(text, out) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperations(registry, journal);
  const lines = text.split("\n");
  for (let index = 0; index < lines.length; index += 1) {
    const frame = decodeFrame(lines[index]);
    if (frame.command === null) {
      continue;
    }
    if (STOP_COMMANDS.indexOf(frame.command) >= 0) {
      return 0;
    }
    try {
      const produced = dispatch(engine, frame.command, frame.tokens);
      produced.forEach((line) => out.push(line));
    } catch (err) {
      out.push("ERR " + (err && err.code ? err.code : "BAD_ARG"));
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const out = [];
  run(input, out);
  const payload = out.length === 0 ? "" : out.join("\n") + "\n";
  process.stdout.write(payload);
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, run, main };
