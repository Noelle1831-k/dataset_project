"use strict";

const fs = require("fs");
const { parseCommand, parsePairs, tokenize } = require("./lexer.js");
const { createOperations } = require("./ops.js");
const { createRegistry } = require("./registry.js");

function dispatch(engine, command, pairs) {
  const handlers = {
    ADD: engine.add,
    UPDATE: engine.update,
    REMOVE: engine.remove,
    PLAN: engine.plan,
    FILTER: engine.filter,
    ROLLBACK: engine.rollback,
  };
  const handler = handlers[command];
  if (!handler) {
    return ["ERR COMMAND"];
  }
  return handler(pairs);
}

function runText(text) {
  const registry = createRegistry();
  const engine = createOperations(registry);
  for (const raw of text.split("\n")) {
    const line = raw.trim();
    if (!line) {
      continue;
    }
    const parsed = parseCommand(tokenize(line));
    if (parsed.command === "EXIT") {
      if (parsed.tail.length) {
        console.log("ERR ARG");
        continue;
      }
      console.log("OK EXIT");
      return 0;
    }
    const pairs = parsePairs(parsed.tail);
    if (!pairs) {
      console.log("ERR SYNTAX");
      continue;
    }
    let lines;
    try {
      lines = dispatch(engine, parsed.command, pairs);
    } catch (error) {
      lines = ["ERR INTERNAL"];
    }
    for (const output of lines) {
      console.log(output);
    }
  }
  return 0;
}

function main() {
  return runText(fs.readFileSync(0, "utf8"));
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { runText, dispatch };
