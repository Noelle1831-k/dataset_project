#!/usr/bin/env node
"use strict";

const fs = require("fs");
const { isValidId, normalizeCommand, tokenize } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { compareCommand, filterCommand } = require("./search");
const { evaluateMetrics } = require("./metrics");

function reportCommand(tokens, engine) {
  if (tokens.length !== 2) return ["ERR ARGS"];
  if (!isValidId(tokens[1])) return ["ERR ID"];
  const dataset = engine.registry.get(tokens[1]);
  if (!dataset) return ["ERR NO_DATASET"];
  return evaluateMetrics(dataset);
}

function createRouter(engine) {
  const handlers = {
    REGISTER: (tokens) => engine.register(tokens),
    UPSERT: (tokens) => engine.upsert(tokens),
    REMOVE: (tokens) => engine.remove(tokens),
    ROLLBACK: (tokens) => engine.rollback(tokens),
    COMPARE: (tokens) => compareCommand(tokens, engine.registry),
    FILTER: (tokens) => filterCommand(tokens, engine.registry),
    REPORT: (tokens) => reportCommand(tokens, engine),
  };
  return function route(tokens) {
    const command = normalizeCommand(tokens[0]);
    if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
    const handler = handlers[command];
    if (!handler) return { lines: ["ERR CMD"], stop: false };
    return { lines: handler(tokens), stop: false };
  };
}

function runProtocol(text) {
  const engine = createOperationEngine();
  const route = createRouter(engine);
  const output = [];
  const inputLines = text.split("\n");
  for (const raw of inputLines) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) continue;
    try {
      const result = route(tokens);
      output.push(...result.lines);
      if (result.stop) break;
    } catch (exc) {
      output.push("ERR INTERNAL");
    }
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

function main() {
  runProtocol(fs.readFileSync(0, "utf8"));
}

if (require.main === module) main();
module.exports = { reportCommand, createRouter, runProtocol, main };
