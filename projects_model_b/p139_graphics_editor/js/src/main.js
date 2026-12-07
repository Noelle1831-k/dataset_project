"use strict";
// Table router and stdin-to-stdout loop for the graphics editor protocol.
const fs = require("fs");
const { tokenize, validId } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { createMetrics } = require("./metrics");
const { findImages, rankImages } = require("./search");

function dispatch(context, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) return { text: "", stop: false };
  const command = tokens[0].toUpperCase();
  if (command === "EXIT" || command === "QUIT") {
    if (tokens.length !== 1) return { text: "ERR SYNTAX", stop: false };
    return { text: "", stop: true };
  }
  if (command === "NEW") return { text: context.engine.create(tokens), stop: false };
  if (command === "EDIT") return { text: context.engine.edit(tokens), stop: false };
  if (command === "REMOVE") return { text: context.engine.remove(tokens), stop: false };
  if (command === "UNDO") return { text: context.engine.undo(tokens), stop: false };
  if (command === "INSPECT") {
    if (tokens.length !== 2) return { text: "ERR SYNTAX", stop: false };
    if (tokens[1].toUpperCase() === "STATS") {
      return { text: context.metrics.stats(), stop: false };
    }
    if (!validId(tokens[1])) return { text: "ERR ID", stop: false };
    const image = context.registry.get(tokens[1]);
    if (image === undefined) return { text: "ERR NOT_FOUND", stop: false };
    return { text: context.metrics.inspect(image), stop: false };
  }
  if (command === "FIND") {
    return { text: findImages(context.registry, tokens.slice(1)), stop: false };
  }
  if (command === "RANK") {
    return { text: rankImages(context.registry, tokens.slice(1)), stop: false };
  }
  return { text: "ERR SYNTAX", stop: false };
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const metrics = createMetrics(registry);
  const context = { registry, journal, engine, metrics };
  let output = "";
  for (const raw of input.split(/\r?\n/)) {
    const result = dispatch(context, raw);
    if (result.text.length > 0) output += result.text + "\n";
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output);
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  return run(input);
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
