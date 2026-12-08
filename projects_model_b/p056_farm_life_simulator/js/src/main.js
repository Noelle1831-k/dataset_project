"use strict";

const fs = require("fs");
const journalModule = require("./journal");
const lexer = require("./lexer");
const metrics = require("./metrics");
const ops = require("./ops");
const registryModule = require("./registry");
const search = require("./search");

const STOP_WORDS = ["EXIT", "QUIT"];

function routeCommand(command, pairs, context) {
  const engine = context.engine;
  if (command === "INIT") {
    return engine.init(pairs);
  }
  if (!engine.active) {
    throw new lexer.LexError("ERR NO_INIT");
  }
  if (command === "PLANT") {
    return engine.plant(pairs);
  }
  if (command === "RAISE") {
    return engine.raiseAnimal(pairs);
  }
  if (command === "TEND") {
    return engine.tend(pairs);
  }
  if (command === "ADVANCE") {
    return engine.advance(pairs);
  }
  if (command === "SELL") {
    return engine.sell(pairs);
  }
  if (command === "FILTER") {
    return search.handleFilter(context.registry, pairs);
  }
  if (command === "REPORT") {
    return metrics.evaluateMetrics(context.registry);
  }
  if (command === "ROLLBACK") {
    const steps = lexer.decodeInt(pairs.steps, 1, 64);
    const depth = context.journal.rollback(context.registry, steps);
    if (depth === undefined) {
      throw new lexer.LexError("ERR ROLLBACK_RANGE");
    }
    return [`OK ROLLBACK steps=${steps} depth=${depth} tick=${context.registry.tick} cash=${context.registry.cash}`];
  }
  throw new lexer.LexError("ERR UNKNOWN_COMMAND");
}

function handleLine(raw, context) {
  let parsed;
  try {
    parsed = lexer.splitLine(raw);
  } catch (err) {
    return { ok: false, lines: [err.code], stop: false };
  }
  if (parsed === null) {
    return { ok: true, lines: [], stop: false };
  }
  if (STOP_WORDS.includes(parsed.command)) {
    return { ok: true, lines: [], stop: true };
  }
  try {
    const pairs = lexer.decodePairs(parsed.tokens);
    const lines = routeCommand(parsed.command, pairs, context);
    return { ok: true, lines, stop: false };
  } catch (err) {
    if (err instanceof lexer.LexError) {
      return { ok: false, lines: [err.code], stop: false };
    }
    return { ok: false, lines: ["ERR BAD_TYPE"], stop: false };
  }
}

function run() {
  const text = fs.readFileSync(0, "utf8");
  const registry = registryModule.createRegistry();
  const context = {
    registry,
    journal: journalModule.createJournal(),
  };
  context.engine = ops.createOperationEngine(registry, context.journal);
  const emitted = [];
  for (const raw of text.split("\n")) {
    const result = handleLine(raw, context);
    for (const line of result.lines) {
      emitted.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (emitted.length > 0) {
    process.stdout.write(emitted.join("\n") + "\n");
  }
  return 0;
}

process.exitCode = run();
