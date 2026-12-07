"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { createEngine } = require("./ops");
const { evaluateFilter } = require("./search");
const { buildReport } = require("./metrics");

function dispatch(cmd, params, engine) {
  if (cmd === "REGISTER") {
    return engine.register(params);
  }
  if (cmd === "ADD") {
    return engine.add(params);
  }
  if (cmd === "UPDATE") {
    return engine.update(params);
  }
  if (cmd === "REMOVE") {
    return engine.remove(params);
  }
  if (cmd === "ROLLBACK") {
    return engine.rollback(params);
  }
  if (cmd === "FILTER") {
    return evaluateFilter(engine.registry, params);
  }
  if (cmd === "REPORT") {
    return buildReport(engine.registry, params);
  }
  throw new lexer.ProtocolError("UNKNOWN_CMD");
}

function handleLine(raw, engine, sink) {
  const line = raw.trim();
  if (!line) {
    return false;
  }
  const { cmd, params } = lexer.tokenize(line);
  if (cmd === "EXIT" || cmd === "QUIT") {
    if (Object.keys(params).length) {
      throw new lexer.ProtocolError("ARGS");
    }
    return true;
  }
  const lines = dispatch(cmd, params, engine);
  for (const item of lines) {
    sink.push(item);
  }
  return false;
}

function run(text, engine, sink) {
  const records = text.split(/\r?\n/);
  for (const raw of records) {
    try {
      if (handleLine(raw, engine, sink)) {
        break;
      }
    } catch (err) {
      if (err instanceof lexer.ProtocolError) {
        sink.push("ERR " + err.code);
      } else {
        throw err;
      }
    }
  }
}

function main() {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const sink = [];
  const input = fs.readFileSync(0, "utf8");
  run(input, engine, sink);
  if (sink.length) {
    process.stdout.write(sink.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  process.exitCode = main();
}

module.exports = { dispatch, handleLine, run, main };
