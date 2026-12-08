"use strict";

const fs = require("fs");

const { LexError, tokenize } = require("./lexer");
const { report } = require("./metrics");
const { createEngine } = require("./ops");
const { leaderboard } = require("./search");

function dispatch(engine, name, params) {
  if (name === "REGISTER") {
    return engine.register(params);
  }
  if (name === "TUNE") {
    return engine.tune(params);
  }
  if (name === "ADVANCE") {
    return engine.advance(params);
  }
  if (name === "REMOVE") {
    return engine.remove(params);
  }
  if (name === "ROLLBACK") {
    return engine.rollback(params);
  }
  if (name === "LEADERBOARD") {
    return leaderboard(engine.registry, params);
  }
  if (name === "REPORT") {
    return report(engine.registry, params, engine.getTick());
  }
  throw new LexError("UNKNOWN");
}

function handleLine(engine, line) {
  const parsed = tokenize(line);
  if (parsed.name === "EXIT" || parsed.name === "QUIT") {
    if (Object.keys(parsed.params).length > 0) {
      throw new LexError("ARG");
    }
    return { lines: [], stop: true };
  }
  return { lines: dispatch(engine, parsed.name, parsed.params), stop: false };
}

function main() {
  // The protocol is deliberately a single synchronous stdin pass.
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  for (const raw of input.split(/\r?\n/)) {
    const line = raw.trim();
    if (line === "") {
      continue;
    }
    try {
      const result = handleLine(engine, line);
      for (const output of result.lines) {
        process.stdout.write(output + "\n");
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      const code = error instanceof LexError ? error.code : "ARG";
      process.stdout.write(`ERR ${code}\n`);
    }
  }
}

if (require.main === module) {
  main();
}

module.exports = { dispatch, handleLine, main };
