"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { ProtocolError, tokenize } = require("./lexer");
const { evaluateMetrics } = require("./metrics");
const { createOperations } = require("./ops");
const { createRegistry } = require("./registry");
const { buildPlaylist, runFilter } = require("./search");

function dispatch(command, fields, operations, registry) {
  if (command === "EXIT" || command === "QUIT") {
    if (Object.keys(fields).length > 0) throw new ProtocolError("SYNTAX");
    return { lines: [], stop: true };
  }
  if (command === "REGISTER") return { lines: [operations.register(fields)], stop: false };
  if (command === "UPDATE") return { lines: [operations.update(fields)], stop: false };
  if (command === "REMOVE") return { lines: [operations.remove(fields)], stop: false };
  if (command === "ROLLBACK") return { lines: [operations.rollback(fields)], stop: false };
  if (command === "FILTER") return { lines: runFilter(registry, fields), stop: false };
  if (command === "PLAYLIST") return { lines: buildPlaylist(registry, fields), stop: false };
  if (command === "REPORT") return { lines: [evaluateMetrics(registry, fields)], stop: false };
  throw new ProtocolError("UNKNOWN_COMMAND");
}

function run() {
  const registry = createRegistry();
  const journal = createJournal();
  const operations = createOperations(registry, journal);
  const input = fs.readFileSync(0, "utf8");
  const lines = input.split(/\r?\n/);
  for (const raw of lines) {
    if (raw.trim() === "") continue;
    try {
      const parsed = tokenize(raw);
      const result = dispatch(parsed.command, parsed.fields, operations, registry);
      for (const line of result.lines) console.log(line);
      if (result.stop) break;
    } catch (error) {
      const code = error && typeof error.code === "string" ? error.code : "INTERNAL";
      console.log("ERR " + code);
    }
  }
  return 0;
}

run();
