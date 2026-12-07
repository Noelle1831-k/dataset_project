"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");

const INIT_KEYS = new Set(["seed", "players", "dice", "sides"]);

function emit(lines) {
  for (const line of lines) {
    process.stdout.write(line + "\n");
  }
}

function dispatch(engine, registry, command, tokens) {
  if (command === "QUIT" || command === "EXIT") {
    return tokens.length > 0 ? { lines: ["ERR ARG"] } : null;
  }
  if (command === "INIT") {
    const decoded = lexer.decodeArgs(tokens, INIT_KEYS);
    return decoded.error ? { lines: ["ERR " + decoded.error] } : engine.initialize(decoded.values);
  }
  if (command === "ROLL") {
    return tokens.length > 0 ? { lines: ["ERR ARG"] } : engine.roll();
  }
  if (command === "UNDO") {
    return tokens.length > 0 ? { lines: ["ERR ARG"] } : engine.undo();
  }
  if (command === "STATE") {
    return tokens.length > 0 ? { lines: ["ERR ARG"] } : engine.state();
  }
  if (command === "FILTER") {
    if (!registry.isReady()) {
      return { lines: ["ERR STATE"] };
    }
    const parsed = search.parseFilter(tokens);
    if (parsed.error) {
      return { lines: ["ERR " + parsed.error] };
    }
    if (!search.validateFor(parsed.spec, registry.getConfig().players)) {
      return { lines: ["ERR RANGE"] };
    }
    return { lines: search.renderSelection(search.select(registry.getRolls(), parsed.spec)) };
  }
  if (command === "STATS") {
    if (tokens.length > 0) {
      return { lines: ["ERR ARG"] };
    }
    if (!registry.isReady()) {
      return { lines: ["ERR STATE"] };
    }
    if (registry.count() === 0) {
      return { lines: ["ERR EMPTY"] };
    }
    return { lines: metrics.renderStats(registry.getRolls(), registry.getConfig().players) };
  }
  return { lines: ["ERR CMD"] };
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (let index = 0; index < lines.length; index += 1) {
    const parsed = lexer.tokenize(lines[index]);
    if (parsed === null) {
      continue;
    }
    const response = dispatch(engine, registry, parsed.command, parsed.tokens);
    if (response === null) {
      break;
    }
    emit(response.lines);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { dispatch, emit, run };
