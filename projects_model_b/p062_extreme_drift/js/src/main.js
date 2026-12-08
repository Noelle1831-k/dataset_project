"use strict";

const fs = require("fs");

const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { CLASS_FILTERS, filterDrivers, leaderboard } = require("./search");
const { renderStats } = require("./metrics");
const { LexError, checkArity, parseUnsigned, tokenize } = require("./lexer");

function handle(engine, tokens) {
  const head = checkArity(tokens);
  if (head === "EXIT" || head === "QUIT") {
    return { lines: ["BYE"], stop: true };
  }
  if (head === "INIT") {
    return { lines: engine.opInit(tokens), stop: false };
  }
  if (head === "REGISTER") {
    return { lines: engine.opRegister(tokens), stop: false };
  }
  if (head === "RUN") {
    return { lines: engine.opRun(tokens), stop: false };
  }
  if (head === "TUNE") {
    return { lines: engine.opTune(tokens), stop: false };
  }
  if (head === "INSPECT") {
    return { lines: engine.opInspect(tokens), stop: false };
  }
  if (head === "FILTER") {
    const floor = parseUnsigned(tokens[1], 0, 2000000000);
    if (!CLASS_FILTERS.includes(tokens[2])) {
      throw new LexError("ARG");
    }
    return { lines: filterDrivers(engine.registry.allDrivers(), floor, tokens[2]), stop: false };
  }
  if (head === "LEADERBOARD") {
    const topK = parseUnsigned(tokens[1], 1, 64);
    return { lines: leaderboard(engine.registry.allDrivers(), topK), stop: false };
  }
  if (head === "STATS") {
    return { lines: [renderStats(engine.registry.allDrivers())], stop: false };
  }
  if (head === "ROLLBACK") {
    return { lines: engine.opRollback(tokens), stop: false };
  }
  return { lines: ["ERR SYNTAX"], stop: false };
}

function runProtocol(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    const line = raw.trim();
    if (line.length === 0) {
      continue;
    }
    let outcome;
    try {
      outcome = handle(engine, tokenize(line));
    } catch (err) {
      const code = err instanceof LexError ? err.code : "SYNTAX";
      outcome = { lines: ["ERR " + code], stop: false };
    }
    for (const text of outcome.lines) {
      console.log(text);
    }
    if (outcome.stop) {
      return 0;
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return runProtocol(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handle, runProtocol, main };
