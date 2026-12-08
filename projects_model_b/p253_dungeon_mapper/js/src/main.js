"use strict";

const fs = require("fs");
const { createJournal } = require("./journal");
const { LexError, parseCommand } = require("./lexer");
const { report } = require("./metrics");
const { EngineError, createEngine } = require("./ops");
const { createRegistry } = require("./registry");
const { query } = require("./search");

function errorLine(error) {
  if (error instanceof EngineError) {
    return error.line;
  }
  if (error instanceof LexError) {
    if (error.code === "ARG") {
      return `ERR ARG field=${error.field}`;
    }
    if (error.code === "UNKNOWN") {
      return `ERR UNKNOWN cmd=${error.field}`;
    }
    return "ERR SYNTAX";
  }
  return "ERR SYNTAX";
}

function dispatch(command, fields, engine) {
  if (command === "INIT") {
    return engine.init(fields);
  }
  if (command === "PLACE") {
    return engine.place(fields);
  }
  if (command === "LINK") {
    return engine.link(fields);
  }
  if (command === "REMOVE") {
    return engine.remove(fields);
  }
  if (command === "ROLLBACK") {
    return engine.rollback(fields);
  }
  if (command === "QUERY") {
    engine.ensureActive();
    return query(engine.registry, fields);
  }
  if (command === "REPORT") {
    engine.ensureActive();
    return report(engine.registry);
  }
  return [];
}

function handleLine(rawLine, engine) {
  try {
    const parsed = parseCommand(rawLine);
    if (parsed === undefined) {
      return { lines: [], stop: false };
    }
    if (parsed.command === "EXIT" || parsed.command === "QUIT") {
      return { lines: [], stop: true };
    }
    return { lines: dispatch(parsed.command, parsed.fields, engine), stop: false };
  } catch (error) {
    return { lines: [errorLine(error)], stop: false };
  }
}

function run(input) {
  const registry = createRegistry();
  const journal = createJournal();
  const engine = createEngine(registry, journal);
  const rendered = [];
  const rows = input.split(/\r\n|\n|\r/);
  for (let index = 0; index < rows.length; index += 1) {
    const result = handleLine(rows[index], engine);
    for (const line of result.lines) {
      rendered.push(line);
    }
    if (result.stop) {
      break;
    }
  }
  if (rendered.length > 0) {
    process.stdout.write(rendered.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = run(input);
}

module.exports = { errorLine, dispatch, handleLine, run };
