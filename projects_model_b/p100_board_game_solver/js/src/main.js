"use strict";

const fs = require("fs");
const { parsePairs, tokenize } = require("./lexer");
const { report } = require("./metrics");
const { createEngine } = require("./ops");
const { filterUnits, rankUnits } = require("./search");

const EXIT_WORDS = ["EXIT", "QUIT"];

function route(engine, command, pairs) {
  switch (command) {
    case "INIT":
      return engine.initialize(pairs);
    case "ADD":
      return engine.addUnit(pairs);
    case "MOVE":
      return engine.moveUnit(pairs);
    case "FILTER":
      return filterUnits(engine, pairs);
    case "RANK":
      return rankUnits(engine, pairs);
    case "REPORT":
      return report(engine, pairs);
    case "UNDO":
      return engine.undo(pairs);
    default:
      return { err: "UNKNOWN", lines: [] };
  }
}

function processLine(engine, line) {
  const tokens = tokenize(line);
  if (tokens.length === 0) {
    return { lines: [], stop: false };
  }
  const command = tokens[0].toUpperCase();
  if (EXIT_WORDS.includes(command)) {
    return { lines: [], stop: true };
  }
  const parsed = parsePairs(tokens.slice(1));
  if (parsed.err) {
    return { lines: [`ERR ${parsed.err}`], stop: false };
  }
  const result = route(engine, command, parsed.pairs);
  if (result.err) {
    return { lines: [`ERR ${result.err}`], stop: false };
  }
  return { lines: result.lines, stop: false };
}

function run() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const physical = input.split(/\r?\n/);
  let rendered = "";
  for (const line of physical) {
    const result = processLine(engine, line);
    if (result.lines.length > 0) {
      rendered += result.lines.join("\n") + "\n";
    }
    if (result.stop) {
      break;
    }
  }
  if (rendered.length > 0) {
    process.stdout.write(rendered);
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = run();
}

module.exports = { route, processLine, run };
