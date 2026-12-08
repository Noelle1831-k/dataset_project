"use strict";
const fs = require("fs");
const { tokenize, parseArgs, only, bounded } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const search = require("./search");

function route(engine, journal, registry, command, args) {
  if (command === "REGISTER") return engine.register(args);
  if (command === "UPDATE") return engine.update(args);
  if (command === "REMOVE") return engine.remove(args);
  if (command === "STITCH") return engine.stitch(args);
  if (command === "INSPECT") return engine.inspect(args);
  if (command === "QUERY") return search.query(registry, args);
  if (command === "ROLLBACK") {
    if (!only(args, ["steps"]) || args.steps === undefined) return "ERR SYNTAX";
    const steps = bounded(args.steps, 1, 256);
    if (steps === null) return "ERR ARG";
    const result = journal.rollback(registry, steps);
    return result.error === null ? result.text : result.error;
  }
  return "ERR UNKNOWN";
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const output = [];
  for (const raw of fs.readFileSync(0, "utf8").split("\n")) {
    const line = raw.trim();
    if (!line) continue;
    const tokens = tokenize(line);
    const command = tokens[0];
    if (command === "EXIT" || command === "QUIT") break;
    let args;
    if (command === "INSPECT" && tokens.length === 2 && tokens[1] === "history") {
      args = {};
    } else {
      args = parseArgs(tokens.slice(1));
    }
    if (args === null) {
      output.push("ERR SYNTAX");
      continue;
    }
    try {
      output.push(route(engine, journal, registry, command, args));
    } catch (error) {
      output.push("ERR INTERNAL");
    }
  }
  if (output.length) process.stdout.write(output.join("\n") + "\n");
}

if (require.main === module) main();
module.exports = { main, route };
