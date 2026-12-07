/* Command router and stdin-to-stdout protocol loop. */
"use strict";

const fs = require("fs");
const { FlowError } = require("./domain");
const { tokenize, parseId } = require("./lexer");
const { createEngine } = require("./ops");
const { filterNotes } = require("./search");
const { inspectNote } = require("./metrics");

function dispatch(engine, raw) {
  const parts = tokenize(raw);
  if (parts.length === 0) return { lines: [], stop: false };
  const command = parts[0].toUpperCase();
  const args = parts.slice(1);
  if (command === "EXIT" || command === "QUIT") return { lines: [], stop: true };
  if (command === "CREATE") return { lines: [engine.create(args)], stop: false };
  if (command === "UPDATE") return { lines: [engine.update(args)], stop: false };
  if (command === "REMOVE") return { lines: [engine.remove(args)], stop: false };
  if (command === "LINK") return { lines: [engine.link(args)], stop: false };
  if (command === "ROLLBACK") return { lines: [engine.rollback(args)], stop: false };
  if (command === "FILTER") return { lines: filterNotes(engine.registry, args), stop: false };
  if (command === "INSPECT") {
    if (args.length !== 1) throw new FlowError("MISSING_ARGS");
    return { lines: [inspectNote(engine.registry, parseId(args[0]))], stop: false };
  }
  throw new FlowError("UNKNOWN_COMMAND");
}

function main() {
  const engine = createEngine();
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    try {
      const result = dispatch(engine, raw);
      for (const line of result.lines) console.log(line);
      if (result.stop) return 0;
    } catch (error) {
      if (error instanceof FlowError) console.log("ERR " + error.code);
      else console.log("ERR INTERNAL");
    }
  }
  return 0;
}

process.exitCode = main();
