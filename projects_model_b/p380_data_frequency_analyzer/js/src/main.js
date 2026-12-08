"use strict";

const fs = require("fs");
const domain = require("./domain");
const lexer = require("./lexer");
const { createOperationEngine } = require("./ops");
const { createRegistry } = require("./registry");

function handleCommand(engine, tokens) {
  const verb = tokens[0];
  const args = tokens.slice(1);
  if (verb === "EXIT" || verb === "QUIT") {
    if (args.length > 0) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    return { lines: [], stop: true };
  }
  if (verb === "REGISTER") {
    if (args.length !== 2) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    if (!lexer.isId(args[0]) || !lexer.isLabel(args[1])) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    return { lines: engine.register(args[0], args[1]), stop: false };
  }
  if (verb === "ADD") {
    if (args.length !== 2) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    if (!lexer.isId(args[0])) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    const value = lexer.decodeInt(args[1]);
    if (value === undefined) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    return { lines: engine.add(args[0], value), stop: false };
  }
  if (verb === "FREQ") {
    if (args.length !== 1) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    if (!lexer.isId(args[0])) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    return { lines: engine.freq(args[0]), stop: false };
  }
  if (verb === "LEADERBOARD") {
    if (args.length !== 2) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    if (!lexer.isId(args[0])) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    const limit = lexer.decodeInt(args[1]);
    if (limit === undefined) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    if (limit < lexer.TOP_K_MIN || limit > lexer.TOP_K_MAX) {
      return { lines: [domain.ERR_RANGE], stop: false };
    }
    return { lines: engine.leaderboard(args[0], limit), stop: false };
  }
  if (verb === "STATS") {
    if (args.length !== 1) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    if (!lexer.isId(args[0])) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    return { lines: engine.stats(args[0]), stop: false };
  }
  if (verb === "FILTER") {
    if (args.length !== 3) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    if (!lexer.isId(args[0])) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    const low = lexer.decodeInt(args[1]);
    const high = lexer.decodeInt(args[2]);
    if (low === undefined || high === undefined) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    if (low > high) {
      return { lines: [domain.ERR_RANGE], stop: false };
    }
    return { lines: engine.filterRange(args[0], low, high), stop: false };
  }
  if (verb === "ROLLBACK") {
    if (args.length !== 1) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    const steps = lexer.decodeInt(args[0]);
    if (steps === undefined) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    if (steps < 0 || steps > lexer.ROLLBACK_MAX) {
      return { lines: [domain.ERR_RANGE], stop: false };
    }
    return { lines: engine.rollback(steps), stop: false };
  }
  if (verb === "INSPECT") {
    if (args.length !== 1) {
      return { lines: [domain.ERR_SYNTAX], stop: false };
    }
    if (!lexer.isId(args[0])) {
      return { lines: [domain.ERR_BAD_ARG], stop: false };
    }
    return { lines: engine.inspect(args[0]), stop: false };
  }
  return { lines: [domain.ERR_UNKNOWN], stop: false };
}

function run(input) {
  const engine = createOperationEngine(createRegistry());
  const output = [];
  for (const raw of input.split(/\r?\n/)) {
    const tokens = lexer.tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    const result = handleCommand(engine, tokens);
    for (const line of result.lines) {
      output.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  run(input);
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { handleCommand, run };
