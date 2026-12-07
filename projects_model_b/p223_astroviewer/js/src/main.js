"use strict";

const fs = require("fs");
const { LexError, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { createFilters, createTops } = require("./search");
const { createReport } = require("./metrics");

function createSession() {
  const registry = createRegistry();
  const journal = createJournal(registry);
  const engine = createEngine(registry, journal);
  const filters = createFilters(registry);
  const tops = createTops(registry);
  const report = createReport(registry);
  const routes = {
    REGISTER: (args) => engine.register(args),
    UPDATE: (args) => engine.update(args),
    REMOVE: (args) => engine.remove(args),
    ROLLBACK: (args) => engine.rollback(args),
    FILTER: (args) => filters.run(args),
    TOP: (args) => tops.run(args),
    REPORT: (args) => report.run(args),
  };
  return { routes };
}

function handle(session, tokens) {
  const verb = tokens[0].toUpperCase();
  const args = tokens.slice(1);
  if (verb === "EXIT" || verb === "QUIT") {
    return { lines: [], stop: true };
  }
  if (!Object.prototype.hasOwnProperty.call(session.routes, verb)) {
    throw new LexError("UNKNOWN_CMD");
  }
  return { lines: session.routes[verb](args), stop: false };
}

function runStream(text, emit) {
  const session = createSession();
  const lines = text.split("\n");
  let index = 0;
  while (index < lines.length) {
    const raw = lines[index];
    index += 1;
    try {
      const tokens = tokenize(raw);
      if (tokens.length === 0) {
        continue;
      }
      const outcome = handle(session, tokens);
      for (const line of outcome.lines) {
        emit(line);
      }
      if (outcome.stop) {
        break;
      }
    } catch (err) {
      if (err instanceof LexError) {
        emit("ERR " + err.code);
      } else {
        emit("ERR SYNTAX");
      }
    }
  }
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  runStream(input, (line) => process.stdout.write(line + "\n"));
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { createSession, handle, runStream, main };
