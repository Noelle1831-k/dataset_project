"use strict";

const fs = require("fs");
const { LexError, tokenize, commandOf, requireArity,
  boundedInt } = require("./lexer");
const { DomainError } = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { renderFilter, topProvinces } = require("./search");
const { evaluateMetrics } = require("./metrics");

function dispatch(tokens, registry, engine, journal) {
  const command = commandOf(tokens);
  const args = tokens.slice(1);
  if (command === "REGISTER") {
    requireArity(args, 6);
    return [engine.register(args)];
  }
  if (command === "MUSTER") {
    requireArity(args, 2);
    return [engine.muster(args)];
  }
  if (command === "MARCH") {
    requireArity(args, 3);
    return [engine.march(args)];
  }
  if (command === "FILTER") {
    return renderFilter(registry, args);
  }
  if (command === "REPORT") {
    if (args.length > 1) {
      throw new LexError("SYNTAX");
    }
    const limit = args.length === 0 ? 3 : boundedInt(args[0], 1, 10);
    return evaluateMetrics(registry, topProvinces(registry, limit));
  }
  if (command === "ROLLBACK") {
    requireArity(args, 1);
    const steps = boundedInt(args[0], 0, 10000);
    const depth = journal.rollback(registry, steps);
    return [`OK ROLLBACK ${steps} ${depth}`];
  }
  throw new LexError("SYNTAX");
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const source = fs.readFileSync(0, "utf8");
  for (const raw of source.split(/\r?\n/)) {
    if (raw.trim().length === 0) {
      continue;
    }
    let lines;
    try {
      const tokens = tokenize(raw);
      const command = commandOf(tokens);
      if (command === "EXIT" || command === "QUIT") {
        break;
      }
      lines = dispatch(tokens, registry, engine, journal);
    } catch (error) {
      if (error instanceof LexError || error instanceof DomainError) {
        lines = [`ERR ${error.code}`];
      } else {
        lines = ["ERR INTERNAL"];
      }
    }
    for (const line of lines) {
      console.log(line);
    }
  }
}

run();

module.exports = { dispatch, run };
