"use strict";
// Command table router and stdin-to-stdout protocol loop.
const fs = require("fs");
const metrics = require("./metrics");
const search = require("./search");
const { LexError, decodePairs, splitLine } = require("./lexer");
const { createEngine } = require("./ops");

function dispatch(command, pairs, engine) {
  switch (command) {
    case "DEFINE": return { text: engine.define(pairs), stop: false };
    case "UPDATE": return { text: engine.update(pairs), stop: false };
    case "REMOVE": return { text: engine.remove(pairs), stop: false };
    case "ROLLBACK": return { text: engine.rollback(pairs), stop: false };
    case "FILTER": return { text: search.renderFilter(engine.registry.shapes(), pairs), stop: false };
    case "REPORT": return { text: metrics.renderReport(engine.registry.shapes()), stop: false };
    default: throw new LexError("UNKNOWN_CMD");
  }
}

function handleLine(line, engine) {
  try {
    const { command, parts } = splitLine(line);
    if (command === "EXIT" || command === "QUIT") return { text: null, stop: true };
    const pairs = decodePairs(parts);
    return dispatch(command, pairs, engine);
  } catch (error) {
    if (error instanceof LexError) return { text: `ERR ${error.code}`, stop: false };
    return { text: "ERR BAD_ARG", stop: false };
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  const engine = createEngine();
  const output = [];
  for (const raw of input.split("\n")) {
    if (raw.trim() === "") continue;
    const result = handleLine(raw, engine);
    if (result.text !== null) output.push(result.text);
    if (result.stop) break;
  }
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
  return 0;
}

main();
