"use strict";

const fs = require("fs");
const { CliError, tokenize, requireNoFields } = require("./lexer");
const { createOperationEngine } = require("./ops");
const { createMetrics } = require("./metrics");

function dispatch(engine, tokens) {
  const command = tokens[0].toUpperCase();
  if (command === "INIT") {
    return { output: engine.initialize(tokens), stop: false };
  }
  if (command === "SWAP") {
    return { output: engine.swap(tokens), stop: false };
  }
  if (command === "UNDO") {
    return { output: engine.undo(tokens), stop: false };
  }
  if (command === "FILTER") {
    return { output: engine.filterColor(tokens), stop: false };
  }
  if (command === "HISTORY") {
    return { output: engine.history(tokens), stop: false };
  }
  if (command === "REPORT") {
    requireNoFields(tokens);
    if (!engine.repository.hasGame()) {
      throw new CliError("ERR NO_GAME");
    }
    return { output: createMetrics(engine.repository).render(), stop: false };
  }
  if (command === "EXIT" || command === "QUIT") {
    requireNoFields(tokens);
    return { output: "OK BYE", stop: true };
  }
  throw new CliError("ERR UNKNOWN");
}

function main() {
  const engine = createOperationEngine();
  const input = fs.readFileSync(0, "utf8");
  let stop = false;
  for (const line of input.split(/\r?\n/)) {
    if (!line.trim() || stop) {
      continue;
    }
    try {
      const result = dispatch(engine, tokenize(line));
      console.log(result.output);
      stop = result.stop;
    } catch (error) {
      if (error instanceof CliError) {
        console.log(error.code);
      } else {
        console.log("ERR ARGS");
      }
    }
  }
  return 0;
}

if (require.main === module) {
  main();
}
