"use strict";

const fs = require("fs");
const { CliError, parseLine } = require("./lexer");
const { createEngine } = require("./ops");
const { filterNodes } = require("./search");
const { renderReport } = require("./metrics");

function dispatch(engine, command, args) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(args).length > 0) {
      throw new CliError("SYNTAX");
    }
    return { lines: [], stop: true };
  }
  if (command === "ADD") {
    return { lines: engine.add(args), stop: false };
  }
  if (command === "LINK") {
    return { lines: engine.link(args), stop: false };
  }
  if (command === "UPDATE") {
    return { lines: engine.update(args), stop: false };
  }
  if (command === "REMOVE") {
    return { lines: engine.remove(args), stop: false };
  }
  if (command === "ROLLBACK") {
    return { lines: engine.rollback(args), stop: false };
  }
  if (command === "FILTER") {
    return { lines: filterNodes(engine.registry, args), stop: false };
  }
  if (command === "REPORT") {
    return { lines: renderReport(engine.registry, args), stop: false };
  }
  throw new CliError("UNKNOWN_CMD");
}

function run(text) {
  const engine = createEngine();
  const output = [];
  for (const raw of text.split("\n")) {
    try {
      const parsed = parseLine(raw);
      if (parsed === null) {
        continue;
      }
      const result = dispatch(engine, parsed.command, parsed.args);
      output.push(...result.lines);
      if (result.stop) {
        break;
      }
    } catch (error) {
      if (error instanceof CliError) {
        output.push(`ERR ${error.code}`);
      } else {
        output.push("ERR INTERNAL");
      }
    }
  }
  return output;
}

function main() {
  const output = run(fs.readFileSync(0, "utf8"));
  if (output.length > 0) {
    process.stdout.write(output.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, run, main };
