#!/usr/bin/env node
"use strict";

const fs = require("fs");
const { fail, requireKeys, splitFields, tokenize } = require("./lexer");
const { renderStats } = require("./metrics");
const { createEngine } = require("./ops");
const { runRoster } = require("./search");

function dispatch(engine, command, fields) {
  if (command === "RECRUIT") {
    return engine.recruit(fields);
  }
  if (command === "UPDATE") {
    return engine.update(fields);
  }
  if (command === "REMOVE") {
    return engine.remove(fields);
  }
  if (command === "DRILL") {
    return engine.drill(fields);
  }
  if (command === "ROLLBACK") {
    return engine.rollback(fields);
  }
  if (command === "ROSTER") {
    return runRoster(engine.registry.units, fields);
  }
  if (command === "STATS") {
    requireKeys(fields, []);
    return renderStats(engine.registry.units, engine.battle);
  }
  return fail("UNKNOWN");
}

function run() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const lines = input.split("\n");
  for (const line of lines) {
    const tokens = tokenize(line);
    if (tokens === null) {
      continue;
    }
    const command = tokens[0].toUpperCase();
    if (command === "EXIT" || command === "QUIT") {
      break;
    }
    try {
      const fields = splitFields(tokens.slice(1));
      const output = dispatch(engine, command, fields);
      for (const result of output) {
        console.log(result);
      }
    } catch (error) {
      console.log("ERR " + (error.code || "VALUE"));
    }
  }
  return 0;
}

if (require.main === module) {
  process.exit(run());
}

module.exports = { dispatch, run };
