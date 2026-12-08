"use strict";

const fs = require("fs");
const { CommandError, lexLine, parseIntToken, parseName, parseStatus, requireArity } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { filterTasks } = require("./search");
const { renderReport, renderTask } = require("./metrics");

function dispatch(verb, args, registry, engine) {
  if (verb === "REGISTER") {
    requireArity(args, 4);
    return engine.register(parseName(args[0], 16), parseName(args[1], 24),
      parseIntToken(args[2], 1, 5), parseIntToken(args[3], 1, 600));
  }
  if (verb === "UPDATE") {
    requireArity(args, 3);
    return engine.update(parseName(args[0], 16), parseIntToken(args[1], 1, 5),
      parseIntToken(args[2], 1, 600));
  }
  if (verb === "PROGRESS") {
    requireArity(args, 2);
    return engine.progress(parseName(args[0], 16), parseIntToken(args[1], 1, 1440));
  }
  if (verb === "REMOVE") {
    requireArity(args, 1);
    return engine.remove(parseName(args[0], 16));
  }
  if (verb === "FILTER") {
    requireArity(args, 4);
    const status = parseStatus(args[0], true);
    const low = parseIntToken(args[1], 1, 5);
    const high = parseIntToken(args[2], 1, 5);
    if (low > high) throw new CommandError("BAD_ARG");
    const limit = parseIntToken(args[3], 1, 100);
    const chosen = filterTasks(registry.all(), status, low, high, limit);
    return [`OK FILTER count=${chosen.length}`].concat(chosen.map(renderTask));
  }
  if (verb === "REPORT") {
    requireArity(args, 0);
    return [renderReport(registry)];
  }
  if (verb === "ROLLBACK") {
    requireArity(args, 1);
    return engine.rollback(parseIntToken(args[0], 1, 10000));
  }
  throw new CommandError("UNKNOWN");
}

function run(text) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  const output = [];
  for (const raw of text.split(/\r?\n/)) {
    const parsed = lexLine(raw);
    if (parsed === null) continue;
    if (parsed.verb === "EXIT" || parsed.verb === "QUIT") break;
    try {
      output.push(...dispatch(parsed.verb, parsed.args, registry, engine));
    } catch (error) {
      output.push(error instanceof CommandError ? `ERR ${error.code}` : "ERR SYNTAX");
    }
  }
  return output;
}

function main() {
  const output = run(fs.readFileSync(0, "utf8"));
  if (output.length > 0) process.stdout.write(output.join("\n") + "\n");
}

main();
