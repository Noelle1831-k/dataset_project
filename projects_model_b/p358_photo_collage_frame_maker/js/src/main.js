"use strict";
const fs = require("fs");
const { tokenize, decodeInt } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { runFilter } = require("./search");
const { buildReport } = require("./metrics");

function handleCommand(command, args, registry, journal, engine) {
  if (command === "REGISTER") return engine.register(args);
  if (command === "PLACE") return engine.place(args);
  if (command === "UPDATE") return engine.update(args);
  if (command === "REMOVE") return engine.remove(args);
  if (command === "FILTER") return runFilter(registry, args);
  if (command === "REPORT" && args.length === 0) return { ok: true, lines: buildReport(registry) };
  if (command === "ROLLBACK") {
    const steps = args.length === 1 ? decodeInt(args[0], 1, 100000) : null;
    const remaining = steps === null ? null : journal.rollback(registry, steps);
    if (remaining === null) return { ok: false, lines: ["ERR ROLLBACK_RANGE"] };
    return { ok: true, lines: [`OK ROLLBACK steps=${steps} remaining=${remaining}`] };
  }
  return { ok: false, lines: ["ERR UNKNOWN_COMMAND"] };
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  journal.commit(registry);
  const engine = createOperationEngine(registry);
  const content = fs.readFileSync(0, "utf8");
  for (const rawLine of content.split(/\r?\n/)) {
    const tokens = tokenize(rawLine);
    if (tokens.length === 0) continue;
    const command = tokens[0].toUpperCase();
    const args = tokens.slice(1);
    if (command === "EXIT" || command === "QUIT") break;
    const result = handleCommand(command, args, registry, journal, engine);
    for (const line of result.lines) console.log(line);
    if (result.ok && engine.mutated) {
      journal.commit(registry);
      engine.reset();
    }
  }
}

main();
