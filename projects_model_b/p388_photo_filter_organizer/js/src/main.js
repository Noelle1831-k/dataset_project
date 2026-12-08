"use strict";

const fs = require("fs");
const { stdout } = process;
const { createLexError, parseLine } = require("./lexer");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");
const { renderReport, renderInspect } = require("./metrics");
const { applyFilter, applyLeaderboard } = require("./search");
const {
  applyRegister,
  applyUpdate,
  applyRemove,
  applyRollback
} = require("./ops");

const EXIT_WORDS = ["EXIT", "QUIT", "EOF"];
const VERBS = {
  REGISTER: applyRegister,
  UPDATE: applyUpdate,
  REMOVE: applyRemove,
  ROLLBACK: applyRollback,
  FILTER: applyFilter,
  LEADERBOARD: applyLeaderboard
};

function createEngine() {
  // Compose the repository, journal and command table into one session.
  const engine = { registry: createRegistry(), journal: createJournal(-1) };

  function handleInspect(fields) {
    const fid = fields.id === undefined ? "" : fields.id;
    const record = engine.registry.get(fid);
    if (record === undefined) {
      throw createLexError("NOT_FOUND");
    }
    return renderInspect(record);
  }

  function handleReport() {
    return renderReport(engine.registry);
  }

  function dispatch(verb, fields) {
    // Route one decoded command to its handler, throwing protocol errors.
    if (verb === "REPORT") {
      return handleReport();
    }
    if (verb === "INSPECT") {
      return handleInspect(fields);
    }
    const handler = VERBS[verb];
    if (handler === undefined) {
      throw createLexError("BAD_COMMAND");
    }
    return handler(engine, fields);
  }

  return { registry: engine.registry, journal: engine.journal, dispatch };
}

function processLine(engine, line) {
  // Convert one raw input line into output lines plus a stop flag.
  if (line.trim().length === 0) {
    return { lines: [], stop: false };
  }
  let parsed;
  try {
    parsed = parseLine(line);
  } catch (err) {
    return { lines: [`ERR ${err.code}`], stop: false };
  }
  if (EXIT_WORDS.includes(parsed.verb)) {
    return { lines: [], stop: true };
  }
  try {
    return { lines: engine.dispatch(parsed.verb, parsed.fields).lines, stop: false };
  } catch (err) {
    return { lines: [`ERR ${err.code}`], stop: false };
  }
}

function run(input) {
  // Drive the session over the supplied text and collect rendered output.
  const engine = createEngine();
  const out = [];
  for (const line of input.split("\n")) {
    const result = processLine(engine, line.replace(/\r/g, ""));
    for (const text of result.lines) {
      out.push(text);
    }
    if (result.stop) {
      break;
    }
  }
  return out;
}

function main() {
  // Read the whole program from stdin and flush one joined output block.
  const input = fs.readFileSync(0, "utf8");
  const lines = run(input);
  if (lines.length > 0) {
    stdout.write(lines.join("\n") + "\n");
  }
  return 0;
}

if (require.main === module) {
  main();
}

module.exports = { createEngine, processLine, run, main };
