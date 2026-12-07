"use strict";

const fs = require("fs");
const { CliError, fail, tokenize } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createOperationEngine } = require("./ops");
const { scanImpact, filterNodes } = require("./search");

function renderError(error) {
  return error.detail ? `ERR ${error.code} ${error.detail}` : `ERR ${error.code}`;
}

function handleCommand(command, args, engine, registry) {
  if (command === "EXIT" || command === "QUIT") {
    if (args.length > 0) {
      return { ok: false, lines: ["ERR ARGS " + command], stop: false };
    }
    return { ok: true, lines: [], stop: true };
  }
  let lines = [];
  if (command === "REGISTER") {
    lines = engine.register(args);
  } else if (command === "UPDATE") {
    lines = engine.update(args);
  } else if (command === "REMOVE") {
    lines = engine.remove(args);
  } else if (command === "IMPACT") {
    lines = scanImpact(registry, args);
  } else if (command === "FILTER") {
    lines = filterNodes(registry, args);
  } else if (command === "ROLLBACK") {
    lines = engine.rollback(args);
  } else {
    fail("UNKNOWN_CMD", command);
  }
  return { ok: true, lines, stop: false };
}

function runProtocol(text, writeLine) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createOperationEngine(registry, journal);
  for (const raw of text.split(/\r?\n/)) {
    const tokens = tokenize(raw);
    if (tokens.length === 0) {
      continue;
    }
    try {
      const result = handleCommand(tokens[0], tokens.slice(1), engine, registry);
      for (const line of result.lines) {
        writeLine(line);
      }
      if (result.stop) {
        break;
      }
    } catch (error) {
      if (!(error instanceof CliError)) {
        throw error;
      }
      writeLine(renderError(error));
    }
  }
  return 0;
}

function main() {
  const input = fs.readFileSync(0, "utf8");
  runProtocol(input, (line) => process.stdout.write(line + "\n"));
}

if (require.main === module) {
  main();
}

module.exports = { renderError, handleCommand, runProtocol, main };
