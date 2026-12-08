"use strict";

const fs = require("fs");
const lexer = require("./lexer");
const metrics = require("./metrics");
const search = require("./search");
const { createEngine } = require("./ops");

function handleCommand(engine, line) {
  const command = line.command;
  if (command === "INIT") {
    return { ok: true, lines: [engine.initialize(line)], stop: false };
  }
  if (command === "TARGET") {
    return { ok: true, lines: [engine.addTarget(line)], stop: false };
  }
  if (command === "ENGAGE") {
    return { ok: true, lines: [engine.engage(line)], stop: false };
  }
  if (command === "UNDO") {
    return { ok: true, lines: [engine.undo(line)], stop: false };
  }
  if (command === "FILTER") {
    if (!engine.mission.initialized) {
      throw new Error("NO_MISSION");
    }
    return { ok: true, lines: search.execute(engine.registry, line), stop: false };
  }
  if (command === "REPORT") {
    lexer.requireNoArgs(line);
    return { ok: true, lines: [engine.report()], stop: false };
  }
  if (command === "STATS") {
    lexer.requireNoArgs(line);
    if (!engine.mission.initialized) {
      throw new Error("NO_MISSION");
    }
    return { ok: true, lines: [metrics.summarize(engine.registry)], stop: false };
  }
  throw new Error("UNKNOWN_CMD");
}

function run(input) {
  const engine = createEngine();
  const rows = input.split(/\r?\n/);
  for (const raw of rows) {
    if (!raw.trim()) {
      continue;
    }
    try {
      const line = lexer.parseLine(raw);
      if (line === null) {
        continue;
      }
      if (line.command === "EXIT" || line.command === "QUIT") {
        lexer.requireNoArgs(line);
        break;
      }
      const result = handleCommand(engine, line);
      for (const output of result.lines) {
        console.log(output);
      }
    } catch (error) {
      const code = error && (error.code || error.message) ? error.code || error.message : "INTERNAL";
      console.log(`ERR ${code}`);
    }
  }
  return 0;
}

if (require.main === module) {
  const input = fs.readFileSync(0, "utf8");
  process.exitCode = run(input);
}

module.exports = { handleCommand, run };
